/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * permissions_cache.cc - Mon Apr 22 19:06:08 2002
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

#include "bc-server/users/permissions_cache.h"
#include "bc-server/modules/cache.h"
#include "bc-server/utils/log.h"
#include "bc-server/sql/recordset.h"
#include "bc-server/sql/field.h"
#include "bc-server/sql/recordset.h"
#include "bc-server/sql/tables/user_groups.h"
#include "bc-server/sql/tables/perm_mappings.h"

#include <omnithread.h>
#include <vector>
#include <map>
#include <set>
#include <algorithm>

using namespace users;

static permissions_cache* pinstance = 0;


static omni_mutex groups_hash_mutex;
static omni_mutex perms_hash_mutex;
static omni_mutex modules_hash_mutex;

permissions_cache*
permissions_cache::instance(){
	return pinstance;
}


permissions_cache::perms_container
permissions_cache::groups_perms( group_i *group ){
	perms_container ret_val;
	omni_mutex_lock l( groups_hash_mutex );
	std::pair<groups_hash_t::iterator,groups_hash_t::iterator> ghit = groups_hash_.equal_range( group->id() );
	for ( groups_hash_t::iterator it = ghit.first; it != ghit.second; it++ ){
		ret_val.push_back( (*it).second );
	}
	return ret_val;
}


bool
permissions_cache::has_perm( group_i *group, permission_i* perm ){
	bool ret_val = false;
	omni_mutex_lock l( groups_hash_mutex );
	std::pair<groups_hash_t::iterator,groups_hash_t::iterator> ghit = groups_hash_.equal_range( group->id() );
	for ( groups_hash_t::iterator it = ghit.first; it != ghit.second; it++ ){
		if ( ( (*it).second->id() == perm->id() ) || ( this->is_parent( (*it).second,  perm )  ) ){
			ret_val = true;
			break;
		}
	}
	return ret_val;
}


bool
permissions_cache::has_perm( users::user_i *user, permission_i *perm ){
	bool ret_val = true;
	groups_cache::group_container groups = gc_->users_groups( user );
	for ( groups_cache::group_container::iterator group = groups.begin(); groups.end() != group; group++ ){
		if ( this->has_perm( *group,perm) ){
			ret_val = false;
			break;
		}
	}
	return ret_val;
}


permission_i*
permissions_cache::root_perm(){
	return root_perm_;
}


permission_i*
permissions_cache::get_perm( int perm_id ){
	permission_i *ret_val = 0;
	omni_mutex_lock l( perms_hash_mutex );
	perms_hash_t::iterator perm = perms_hash_.find( perm_id );
	if ( perms_hash_.end() != perm ){
		ret_val = (*perm).second;
	}
	return ret_val;
}

bool
permissions_cache::add_perm( permission_i *perm ) {
	if ( perm ) {
		perm->_add_ref();
		perms_hash_mutex.lock();
		perms_hash_.insert( perms_hash_t::value_type( perm->id(), perm ) );
		perms_hash_mutex.unlock();
		modules::entry_i *mentry = perm->module_ptr();
		if ( mentry ) {
			module_perms_hash_t *mhash = 0;
			modules_hash_mutex.lock();
			modules_hash_t::iterator it = modules_hash_.find( mentry->id() );
			if ( modules_hash_.end() != it ){
				mhash = (*it).second;
			} else {
				mhash = new module_perms_hash_t;
				modules_hash_.insert( modules_hash_t::value_type( mentry->id(), mhash ) );
			}
			module_perms_hash_t::iterator found = mhash->find( mentry->id() );
			if ( mhash->end() == found ){
				mhash->insert( module_perms_hash_t::value_type( mentry->id(), perm ) );
			}
			modules_hash_mutex.unlock();
		}
		return true;
	} else {
		(*LOG(LOG_ERR,"perm_cache")) << "Was passed a null pointer to add, naturally I refuse to do so." << std::endl;
		return false;
	}
}

bool
permissions_cache::add_perm_to_group( group_i *group,permission_i* perm ){
	if ( ! this->has_perm( group,perm ) ){
		groups_hash_mutex.lock();
		groups_hash_.insert( groups_hash_t::value_type( group->id(),perm ) );
		groups_hash_mutex.unlock();
		return true;
	} else {
		return false;
	}
}

bool
permissions_cache::grant_perm_to_group( group_i *group,permission_i* perm ){
	bool ret_val = false;
	if ( ! this->has_perm( group,perm ) ){
		sql::tables::perm_mappings table;
		sql::row< utils::tuple< 
			sql::tables::perm_mappings::grp<>,
			sql::tables::perm_mappings::perm<> > > rw(table);
		
		rw.field<0>()->set( group->id() );
		rw.field<1>()->set( perm->id() );

		if ( rw.write_values() ) {
			ret_val =  this->add_perm_to_group( group, perm );
		}
	}
	if ( ! ret_val ) {
		(*LOG(LOG_ERR,"perm_cache")) << "failed to add group id: " << group->id() << " to permission id: " << perm->id() << "\n";
	}
	return ret_val;
}

bool
permissions_cache::remove_perm_from_group( group_i *group, permission_i *perm ){
	bool ret_val = false;
	if ( this->has_perm( group,perm ) ){
		sql::tables::perm_mappings table;
		sql::row<> rw(table);
		sql::tables::perm_mappings::id<> where;
		where.set( group->id() );
		if  ( rw.remove( where ) ) {
			omni_mutex_lock l( groups_hash_mutex );
			std::pair<groups_hash_t::iterator,groups_hash_t::iterator> ghit = groups_hash_.equal_range( group->id() );
			for ( groups_hash_t::iterator it = ghit.first; it != ghit.second; it++ ){
				if (  (*it).second->id() == perm->id() ) {
					groups_hash_.erase( it );
					ret_val = true;
					break;
				}
			}
		}
	}

	if ( ! ret_val ) {
		(*LOG(LOG_ERR,"perm_cache")) << "failed to remove group id: " << group->id() << " from permission id: " << perm->id() << "\n";
	}

	return ret_val;
}

bool
permissions_cache::is_parent( permission_i *parent, permission_i *perm ){
	if ( ! parent->is_root() ) {
		return this->is_parent( parent->parent_node(),perm );
	}
	return false;
}


bool
permissions_cache::initialize(){
	if (pinstance == 0){  // is it the first call?
                pinstance = new permissions_cache; // create sole instance
		callback cb;
		::utils::register_callback( cb );
		return true;
        } else {
		return false;
	}
}

void
permissions_cache::read_perms(){
	perms_hash_mutex.lock();
	perms_hash_.clear();
	perms_hash_mutex.unlock();
	
	typedef utils::tuple<
		sql::tables::permissions::id<>,     // 0
		sql::tables::permissions::parent<>  // 1
		> tuple_type;

	sql::tables::permissions table;
	sql::recordset< tuple_type > rs( table );
	rs.exec();

	bool inserted = true;
	std::set<int> keys;
	while ( inserted ) {
		inserted = false;
		for ( sql::recordset< tuple_type >::iterator row = rs.begin(); rs.end() != row; row++ ){

			if ( ! keys.count( (*row)->field<0>()->get() ) ) { // make sure we haven't already inserted it
				permission_i *perm = 0;
				if ( (*row)->field<0>()->get() == (*row)->field<1>()->get() ) { // does id == parent
					root_perm_ = new permission_i( (*row)->field<0>()->get() );
					perm = root_perm_;
					this->add_perm( perm );
					inserted = true;
					keys.insert( (*row)->field<0>()->get() );
				} else {
					permission_i *parent = this->get_perm( (*row)->field<1>()->get() );
					if ( parent ) {
						perm = new permission_i( (*row)->field<0>()->get() );
						this->add_perm( perm );
						inserted = true;
						keys.insert( (*row)->field<0>()->get() );
					}
				}
			}

		}
	}

	if ( ! root_perm_ ) {
		(*LOG(LOG_ERR,"perm_cache")) << "failed to find root permission\n";
	}
	if ( keys.size() != rs.size() ) {
		for ( sql::recordset<tuple_type>::iterator row = rs.begin(); rs.end() != row; row++ ){
			if ( ! keys.count( (*row)->field<0>()->get() ) ) {
				(*LOG(LOG_ERR,"perm_cache"))  
					<< "Unable to find parent id " 
					<< (*row)->field<1>()->get() 
					<< " for perm id " 
					<< (*row)->field<0>()->get() 
					<< std::endl;
			}
		}
	}
}



void
permissions_cache::read_groups(){

	typedef utils::tuple<
		sql::tables::perm_mappings::grp<>,
		sql::tables::perm_mappings::perm<> > tuple_type;

	sql::tables::perm_mappings table;
	sql::recordset< tuple_type > rs( table );
	rs.exec();

	for ( sql::recordset< tuple_type >::iterator row = rs.begin(); rs.end() != row; row++ ){
		permission_i *perm = this->get_perm( (*row)->field<1>()->get() );
		group_i *group = gc_->get_group( (*row)->field<0>()->get() );

		if ( ( ! perm ) || ( ! group ) || ( ! this->add_perm_to_group( group,perm ) ) ){
			(*LOG(LOG_ERR,"perm_cache"))  
				<< "Unable to add perm id "
				<< (*row)->field<1>()->get() 
				<< " to group id " 
				<< (*row)->field<0>()->get() 
				<< std::endl;
		}
	}

}



permissions_cache::permissions_cache() :
	root_perm_(0),
	gc_( groups_cache::instance() )
{
	this->read_perms();
	this->read_groups();
}




bool
permissions_cache::callback::shutdown() {
	delete pinstance;
	pinstance = 0;
	return true;
};

permissions_cache::callback*
permissions_cache::callback::clone() const {
	return new callback;
}

std::string
permissions_cache::callback::name() const {
	return "permissions cache";
}


permissions_cache::~permissions_cache(){
	delete root_perm_;
}
