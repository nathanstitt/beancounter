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

//#include "bc-server/permissions/cache.h"



#include <string>
#include <vector>
using namespace USERS;

group_i::group_i( int id ) :
	id_(id),
	mr( SQL::TABLES::groups() )
{
	this->init_common();
	where_.set_value( id_ );
	mr.get_values(where_);
	std::string label("Group ");
	label += name_.string_get();
	this->set_label( label );

}


group_i::group_i() :
	id_( 0 ),
	mr( SQL::TABLES::groups() )
{
	this->init_common();
	mr.set_sequence(sequence_);
}


void
group_i::init_common(){
	mr.add_field( name_ );
	mr.add_field( description_ );
}



TYPES::string_obj_ptr
group_i::name(){
	TYPES::string_obj_i *ret_val = new TYPES::string_obj_i("Name");
	name_.set_notify( ret_val );
	if ( id_ ) {
		ret_val->set_mandatory( true );
	}
	return ret_val->_this();
}

TYPES::string_obj_ptr 
group_i::description(){
	TYPES::string_obj_i *ret_val = new TYPES::string_obj_i("Name");
	description_.set_notify( ret_val );
	if ( id_ ) {
		ret_val->set_mandatory( true );
	}
	return ret_val->_this();

}

USERS::users_seq* 
group_i::users_belonging(){
	USERS::users_seq *ret_val = new USERS::users_seq;

// 	// aquire a database handle
// 	SQL::sql *handle = ::SQL::sql::handle();

// 	// perform our select
// 	SQL::recordset rs=handle->select("select usr from user_groups where grp = "+id_);
// 	CORBA::ULong i = 0;
// 	// loop through results
// 	while ( !rs.eof() ){
// 		SQL::row row=rs.currow();

// 		user_i *user = new user_i( row[0] );
// 		ret_val->length( i+1 );
// 		(*ret_val)[i]=user->_this();
// 		i++;
// 		rs.next();
// 	}
// 	handle->release();
	return ret_val;
}


PERMISSIONS::permissions_seq* 
group_i::permissions_granted(){
	PERMISSIONS::permissions_seq *ret_val = new PERMISSIONS::permissions_seq;
	return ret_val;
}




CORBA::Boolean
group_i::add_user(USERS::user_ptr user) {
	return false;
}

CORBA::Boolean
group_i::del_user(USERS::user_ptr user) {
	return false;

}


CORBA::Boolean
group_i::sync(){
	return mr.write_values();
};


int
group_i::curval(){
	return id_;
}

int
group_i::operator=( int value ){
	id_ = value;
	where_.set_value( id_ );
	mr.get_values(where_);
	return value;
}


group_i::~group_i(){

}
