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
#include "bc-server/sql/sql.h"
#include "bc-server/sql/row_container.h"
#include "bc-server/sql/tables/groups.h"
#include "bc-server/sql/tables/user_groups.h"
#include "bc-server/sql/recordset.h"
#include "bc-server/users/group.h"
#include <omnithread.h>
#include <algorithm>

using namespace USERS;

static group_cache* pinstance = 0;
static omni_mutex groups_mutex;

group_cache*
group_cache::instance(){
	if (pinstance == 0){  // is it the first call?
		pinstance = new group_cache; // create sole instance
	}
	return pinstance;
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

	SQL::row_container rc;
	SQL::TABLES::groups::id<> id_field;
	rc.add_field( id_field );
	SQL::TABLES::groups groups;

	SQL::recordset rs( groups , rc );

	for ( SQL::recordset::iterator it = rs.begin(); rs.end() != it; it++ ){
		SQL::TABLES::groups::id<> *id = (*it)->get_field<SQL::TABLES::groups::id<> >(0);
		
		assert( id );
		assert( ! group_hash_.count( id->get() ) );

		USERS::group_i *entry = new USERS::group_i( id->get() );
		entry->_add_ref();
		group_hash_.insert( std::pair<int,group_i*>( id->get() , entry ) );
	}
}

void
group_cache::load_user_group_mappings(){
	SQL::row_container rc;
	SQL::TABLES::user_groups::usr<> user_field;
	SQL::TABLES::user_groups::grp<> group_field;
	rc.add_field( user_field );
	rc.add_field( group_field );
	SQL::TABLES::user_groups user_groups;

	SQL::recordset rs( user_groups , rc );

	for ( SQL::recordset::iterator it = rs.begin(); rs.end() != it; it++ ){
		SQL::TABLES::user_groups::usr<> *user = (*it)->get_field<SQL::TABLES::user_groups::usr<> >(0);
		SQL::TABLES::user_groups::grp<> *group = (*it)->get_field<SQL::TABLES::user_groups::grp<> >(1);

		assert( user );
		assert( group );

		group_i *group_obj = this->get_group( group->get() );
		assert( group_obj );

		this->add_group_to_user( user->get(), group_obj );

	}
}

group_cache::group_cache(){
	this->load_groups();
	this->load_user_group_mappings();
}

bool
group_cache::add_group_to_user( int user,group_i* group ){

	user_hash_type::iterator it = user_hash_.find( user );

	if ( user_hash_.end() != it ){
		(*it).second->push_back( group );
	} else {
		std::vector<group_i*> *uv = new std::vector<group_i*>;
		uv->push_back(group);
		user_hash_[ user ] = uv;
	}
	return true;
}


group_cache::users_groups_type*
group_cache::cug(){
	users_groups_type *ret_val;

 	USERS::current_user *cur_user = USERS::current_user::instance();

 	USERS::user_i *user = cur_user->user();

 	if ( user ) {
		omni_mutex_lock l( groups_mutex );
 		user_hash_type::iterator it = user_hash_.find( user->curval() );
 		if ( user_hash_.end() != it ){
 			ret_val = (*it).second;
 		}
 	}
	return ret_val;
}

std::vector<group_i*>
group_cache::all_groups(){
	std::vector<group_i*> ret_val;
	for ( group_hash_type::iterator it = group_hash_.begin(); group_hash_.end() != it; it++){
		ret_val.push_back( (*it).second );
	}
	return ret_val;
}
