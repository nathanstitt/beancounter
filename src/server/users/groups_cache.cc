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
#include "bc-server/users/group_cache.h"
#include "bc-server/users/current_user.h"
#include "bc-server/sql/sql_ptr.h"
#include "bc-server/sql/recordset.h"
#include "bc-server/sql/tables/groups.h"
#include "bc-server/sql/tables/user_groups.h"
#include "bc-server/sql/recordset.h"
#include "bc-server/users/group.h"
#include <omnithread.h>
#include <algorithm>

using namespace users;

static group_cache* pinstance = 0;
static omni_mutex groups_mutex;

group_cache*
group_cache::instance(){
	return pinstance;
}

bool
group_cache::initialize(){
	if (pinstance == 0){  // is it the first call?
                pinstance = new group_cache; // create sole instance
		callback cb;
		::utils::register_callback( cb );
		return true;
        } else {
		return false;
	}
}

bool
group_cache::callback::shutdown() {
	delete pinstance;
	pinstance = 0;
	return true;
};

group_cache::callback*
group_cache::callback::clone() const {
	return new callback;
}

std::string
group_cache::callback::name() const {
	return "group cache";
}

group_cache::group_cache(){
	this->load_groups();
	this->load_user_group_mappings();
}

group_i*
group_cache::get_group( const int id ){
	group_i *ret_val = 0;
	group_hash_type::iterator it = group_hash_.find( id );
	if ( group_hash_.end() != it ){
		ret_val = (*it).second;
	}
	return ret_val;
}

void
group_cache::load_groups(){
	group_hash_.clear();

	sql::tables::groups table;
	sql::recordset< utils::tuple< sql::tables::groups::id<> > > rs( table );
	rs.exec();
	for ( sql::recordset< utils::tuple< sql::tables::groups::id<> > >::iterator row = rs.begin(); rs.end() != row; row++ ){
		users::group_i *entry = new users::group_i( (*row)->field<0>()->get() );
		entry->_add_ref();
		group_hash_.insert( std::pair<int,group_i*>( entry->curval() , entry ) );
	}
}

void
group_cache::load_user_group_mappings(){

	typedef utils::tuple<
		sql::tables::user_groups::grp<>,
		sql::tables::user_groups::usr<>	> tuple_type;

	sql::tables::user_groups table;
	sql::recordset< tuple_type > rs( table );

	rs.exec();
	for ( sql::recordset< tuple_type >::iterator row = rs.begin(); rs.end() != row; row++ ){

		group_i *group_obj = this->get_group( (*row)->field<0>()->get() );
		assert( group_obj );

		this->add_group_to_user( (*row)->field<1>()->get(), group_obj );



	}

}


bool
group_cache::add_group_to_user( int user,group_i* group ){

	user_hash_type::iterator it = user_hash_.find( user );

	if ( user_hash_.end() != it ){
		(*it).second->push_back( group );
	} else {
		std::list<group_i*> *uv = new std::list<group_i*>;
		uv->push_back(group);
		user_hash_[ user ] = uv;
	}
	return true;
}


std::list<group_i*>
group_cache::users_groups( user_i *user ){
	std::list<group_i*> ret_val;
	omni_mutex_lock l( groups_mutex );
	user_hash_type::iterator it = user_hash_.find( user->curval() );
	if ( user_hash_.end() != it ){
		ret_val = *(*it).second;
	}
 	
	return ret_val;
}

std::list<group_i*>
group_cache::all_groups(){
	std::list<group_i*> ret_val;
	for ( group_hash_type::iterator it = group_hash_.begin(); group_hash_.end() != it; it++){
		ret_val.push_back( (*it).second );
	}
	return ret_val;
}
