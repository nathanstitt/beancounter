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


#include "bc-server/users/group.h"
#include "bc-server/utils/log.h"

#include "bc-server/sql/tables/user_groups.h"



#include <string>
#include <vector>
using namespace users;

group_i::group_i( int id ) :
	rs( sql::tables::groups() )
{
	this->set_id( id );
}

group_i::group_i() :
	id_( 0 ),
	rs( sql::tables::groups() )
{
	rs.add_row();
	this->read_values();
	row->set_sequence(sequence_);
}

void
group_i::read_values(){
	if ( ! rs.empty() ){
		row = * ( rs.begin() );
		name_ 	      = row->field<0>();
		description_  = row->field<1>();
	} else {
		(*LOG(LOG_ERR,"users::group")) << "Failed to read values" << std::endl;
	}
}


void
group_i::set_id(int value){
	if ( id_ ){
		groups_cache *gc = groups_cache::instance();
		gc->add_group( this );
	}
	id_ = value;
	where_.set( id_ );
	rs.exec( &where_ );
	this->read_values();
	std::string label("Module ");
	label += name_->string_get();
	this->set_label( label );
}


CORBA::Long
group_i::id(){
	return id_;
}

types::string_obj_ptr
group_i::name(){
	types::string_obj_i *ret_val = new types::string_obj_i("Name");
	name_->observe( ret_val );
	if ( id_ ) {
		ret_val->set_mandatory( true );
	}
	return ret_val->_this();
}

types::string_obj_ptr 
group_i::description(){
	types::string_obj_i *ret_val = new types::string_obj_i("Name");
	description_->observe( ret_val );
	if ( id_ ) {
		ret_val->set_mandatory( true );
	}
	return ret_val->_this();

}

users::users_seq* 
group_i::users_belonging(){
	users::users_seq *ret_val = new users::users_seq;
	sql::tables::user_groups table;
	sql::recordset< utils::tuple< sql::tables::user_groups::usr<> > > rs( table );
	rs.exec();
	int i = 0;
	for ( sql::recordset< utils::tuple< sql::tables::user_groups::usr<> > >::iterator row = rs.begin(); rs.end() != row; row++ ){
		user_i *user = new user_i( (*row)->field<0>()->get() );
		ret_val->length( i+1 );
 		(*ret_val)[i]=user->_this();
 		i++;
	}
	return ret_val;
}


permissions_seq* 
group_i::permissions_granted(){
	permissions_seq *ret_val = new permissions_seq;
	if ( id_ ) {
		permissions_cache *permc = permissions_cache::instance();
		permissions_cache::perms_container *pc = permc->groups_perms( id_ );
		ret_val->length( pc->size() );
		int i = 0;
		for ( permissions_cache::perms_container::iterator it = pc->begin(); pc->end() != it; it++ ){
			(*ret_val)[i++]= (*it)->_this();
		}
	}
	return ret_val;
}


user_ptr
group_i::create_user(){
	user_i *new_user = new user_i;
	return new_user->_this();
}

//! sequence of users who are admins for this group
users::users_seq*
group_i::administrators(){
	users_seq *ret_val = new users_seq;
	if ( id_ ) {
		groups_cache *gc = groups_cache::instance();
		groups_cache::user_container uc = gc->user_admins( id_ );
		ret_val->length( uc.size() );
		int i = 0;
		for ( groups_cache::user_container::iterator it = uc.begin(); uc.end() != it; it++ ){
			user_i *usr = new user_i( *it );
			(*ret_val)[i++]= usr->_this();
		}
	}
	return ret_val;
}


CORBA::Boolean
group_i::add_user(users::user_ptr user) {
	return false;
}

CORBA::Boolean
group_i::del_user(users::user_ptr user) {
	return false;
}



CORBA::Boolean
group_i::sync(){
	if ( id_ ) {
		where_.set( id_ );
		row->set_where( where_ );
	}
	bool ret_val =  row->write_values();
	if ( ! id_ ){
 		id_ = sequence_.get();
 	}
 	return ret_val;
};


int
group_i::curval(){
	return id_;
}

int
group_i::operator=( int id ){
	this->set_id( id );
	return id;
}


group_i::~group_i(){

}
