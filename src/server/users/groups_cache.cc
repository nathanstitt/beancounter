/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2001 Nathan Stitt  
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public  
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of   
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this software; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */

#include "bc-server/utils/log.h"
#include "bc-server/users/groups_cache.h"
#include "bc-server/users/current_user.h"
#include "bc-server/sql/sql_ptr.h"
#include "bc-server/sql/recordset.h"
#include "bc-server/sql/tables/groups.h"
#include "bc-server/sql/tables/user_groups.h"
#include "bc-server/sql/tables/group_admins.h"
#include "bc-server/sql/recordset.h"
#include "bc-server/users/group.h"
#include <omnithread.h>
#include <set>
#include <algorithm>

using namespace users;

static groups_cache* pinstance = 0;

static omni_mutex user_hash_mutex;
static omni_mutex user_admin_hash_mutex;
static omni_mutex group_admin_hash_mutex;
static omni_mutex group_hash_mutex;

groups_cache*
groups_cache::instance(){
	return pinstance;
}

bool
groups_cache::initialize(){
	if (pinstance == 0){  // is it the first call?
                pinstance = new groups_cache; // create sole instance
		callback cb;
		::utils::register_callback( cb );
		return true;
        } else {
		return false;
	}
}

bool
groups_cache::callback::shutdown() {
	delete pinstance;
	pinstance = 0;
	return true;
};

groups_cache::callback*
groups_cache::callback::clone() const {
	return new callback;
}

std::string
groups_cache::callback::name() const {
	return "group cache";
}

groups_cache::groups_cache(){
	this->load_groups();
	this->load_user_group_mappings();
	this->load_admin_mappings();
}

group_i*
groups_cache::get_group( int group_id ){
	group_i *ret_val = 0;
	omni_mutex_lock l( group_hash_mutex );

	group_hash_type::iterator it = group_hash_.find( group_id );
	if ( group_hash_.end() != it ){
		ret_val = (*it).second;
	}
	return ret_val;
}

groups_cache::user_container
groups_cache::user_admins( int group_id ) {
	user_container ret_val;
	omni_mutex_lock l( group_admin_hash_mutex );
	for  (group_admin_hash_type::iterator it = group_admin_hash_.find( group_id );  group_admin_hash_.end() != it; it++ ){
		ret_val.push_back( (*it).second );
	}
	return ret_val;
}

void
groups_cache::load_groups(){

	group_hash_.clear();
	sql::tables::groups table;

	typedef utils::tuple< 
		sql::tables::groups::id<>,
		sql::tables::groups::parent<>
		> tuple_type;

	sql::recordset<tuple_type> rs( table );
	rs.exec();
	bool inserted = true;
	std::set<int> keys;
	while ( inserted ) {
		inserted = false;
		for ( sql::recordset<tuple_type>::iterator row = rs.begin(); rs.end() != row; row++ ){
			if ( ! keys.count( (*row)->field<0>()->get() ) ) { // make sure we haven't already inserted it
				if ( (*row)->field<0>()->get() == (*row)->field<1>()->get() ) {
					(*LOG(LOG_DEBUG,"grps_cache"))  << "Loading Group id: " << (*row)->field<0>()->get() << std::endl;
					root_group_ = new users::group_i( (*row)->field<0>()->get() );
					root_group_->_add_ref();
					group_hash_mutex.lock();
					group_hash_.insert( group_hash_type::value_type( (*row)->field<0>()->get(), root_group_ ) );
					group_hash_mutex.unlock();
					inserted = true;
					keys.insert( (*row)->field<0>()->get() );
				} else {
					group_i *grp = this->get_group( (*row)->field<1>()->get() );
					if ( grp ) {
						group_i * new_group = new users::group_i( (*row)->field<0>()->get() );
						new_group->_add_ref();
						new_group->set_parent( grp );
						group_hash_mutex.lock();
						group_hash_.insert( group_hash_type::value_type( (*row)->field<0>()->get() , new_group ) );
						group_hash_mutex.unlock();
						inserted = true;
						keys.insert( (*row)->field<0>()->get() );
					}
				}
			}
		}
	}

	if ( keys.size() != rs.size() ) {
		for ( sql::recordset<tuple_type>::iterator row = rs.begin(); rs.end() != row; row++ ){
			if ( ! keys.count( (*row)->field<0>()->get() ) ) {
				(*LOG(LOG_ERR,"grps_cache"))  
					<< "Unable to find parent id " 
					<< (*row)->field<1>()->get() 
					<< " for group id " 
					<< (*row)->field<0>()->get() 
					<< std::endl;
			}
		}

	}

}

void
groups_cache::load_admin_mappings(){
	typedef utils::tuple<
		sql::tables::group_admins::grp<>,
		sql::tables::group_admins::usr<> > tuple_type;

	sql::tables::group_admins table;
	sql::recordset< tuple_type > rs( table );
	rs.exec();
	for ( sql::recordset< tuple_type >::iterator row = rs.begin(); rs.end() != row; row++ ){
		group_i *group = this->get_group( (*row)->field<0>()->get() );
		if ( group ) {
			user_admin_hash_mutex.lock();
			user_admin_hash_.insert( user_admin_hash_type::value_type( (*row)->field<0>()->get(), group ) );
			user_admin_hash_mutex.unlock();
			group_admin_hash_mutex.lock();
			group_admin_hash_.insert( group_admin_hash_type::value_type( (*row)->field<0>()->get(),(*row)->field<1>()->get() ) );
			group_admin_hash_mutex.unlock();
		} else {
			(*LOG(LOG_ERR,"grps_cache"))  
				<< "Could not find group id " 
				<< (*row)->field<0>()->get() 
				<< " for admin id " 
				<<  (*row)->field<1>()->get() 
				<< std::endl;
		}
	}
}


void
groups_cache::load_user_group_mappings(){
	typedef utils::tuple<
		sql::tables::user_groups::grp<>,
		sql::tables::user_groups::usr<>	> tuple_type;

	sql::tables::user_groups table;
	sql::recordset< tuple_type > rs( table );

	rs.exec();
	for ( sql::recordset< tuple_type >::iterator row = rs.begin(); rs.end() != row; row++ ){
		group_i *group_obj = this->get_group( (*row)->field<0>()->get() );
		if ( group_obj ) {
			this->add_group_to_user( (*row)->field<1>()->get(), group_obj );
		} else {
			(*LOG(LOG_ERR,"grps_cache"))  
				<< "Could not find group id " 
				<< (*row)->field<0>()->get() 
				<< " for user id " 
				<<  (*row)->field<1>()->get() 
				<< std::endl;
		}

	}
}


bool
groups_cache::add_group_to_user( int user,group_i* group ){
	omni_mutex_lock l( user_hash_mutex );
	std::pair<user_hash_type::iterator,user_hash_type::iterator> uit = user_hash_.equal_range( user );

	for ( user_hash_type::iterator it = uit.first; it != uit.second; it++ ){
		if ( (*it).second == group ) {
			return false;
		}
	}

	user_hash_.insert( user_hash_type::value_type( user,group ) );
	
	return true;
}


groups_cache::group_container
groups_cache::users_groups( user_i *user ){
	group_container ret_val;
	omni_mutex_lock l( user_hash_mutex );
	std::pair<user_hash_type::iterator,user_hash_type::iterator> uit = user_hash_.equal_range( user->id() );

	for ( user_hash_type::iterator it = uit.first; it != uit.second; it++ ){
		ret_val.push_back ( (*it).second );
	}
 	
	return ret_val;
}

groups_cache::group_container
groups_cache::all_groups(){
	group_container ret_val;
	omni_mutex_lock l( group_hash_mutex );
	for ( group_hash_type::iterator it = group_hash_.begin(); group_hash_.end() != it; it++){
		ret_val.push_back( (*it).second );
	}
	return ret_val;
}





bool
groups_cache::add_group( group_i *group ){
	group->id();

	if ( ! this->get_group( group->id() ) ){
		group_hash_mutex.lock();
		group_hash_.insert( group_hash_type::value_type( group->id(),group ) );
		group_hash_mutex.unlock();
	}
 
	return true;
}


groups_cache::~groups_cache(){
	//	delete root_group_;
}
