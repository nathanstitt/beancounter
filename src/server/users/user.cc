/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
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

#include "bc-server/users/user.h"
#include "bc-server/users/permissions_cache.h"
#include "bc-server/utils/log.h"
#include "bc-server/utils/user_cookie.h"


extern omni_thread::key_t key;

using namespace users;

user_i::user_i( int id ) : 
	rs( sql::tables::users() )
{
	this->set_id( id );
}


user_i::user_i() : 
	savable_i( "New User" ),
	id_( 0 ),
	rs( sql::tables::users() )
{
	rs.add_row();
	this->read_values();
	row->set_sequence(sequence_);
}


void
user_i::read_values(){
	if ( ! rs.empty() ){
		row 	    = * ( rs.begin() );

		last_login_ = row->field<0>();
		created_on_ = row->field<1>();
		login_ 	    = row->field<2>();
 		disabled_   = row->field<3>();
		password_   = row->field<4>();
	} else {
		(*LOG(LOG_ERR,"users::user")) << "Failed to read values" << std::endl;
	}
}


void
user_i::set_id(int value){
	id_ = value;
	where_.set( id_ );
	rs.exec( &where_ );
	this->read_values();
	std::string label("User ");
	label += login_->string_get();
	this->set_label( label );
}

CORBA::Long
user_i::id(){
	return id_;
}

types::date_obj_ptr
user_i::last_login(){
	types::date_obj_i *ret_val = new types::date_obj_i;
	last_login_->observe( ret_val );
	return ret_val->_this();
}

//! Date account was created.
types::date_obj_ptr
user_i::created_on(){
	types::date_obj_i *ret_val = new types::date_obj_i;
	last_login_->observe( ret_val );
	return ret_val->_this();
}

//! user's login
types::string_obj_ptr
user_i::login(){
	types::string_obj_i *ret_val = new types::string_obj_i("Name");
	std::cout << ret_val->get() << std::endl;
	login_->observe ( ret_val );
	ret_val->set_mandatory( true );
	return ret_val->_this();
}

//! Password
//types::string_obj_ptr
types::string_obj_ptr
user_i::password(){
	types::string_obj_i *ret_val = new types::string_obj_i("Password");
	password_->observe( ret_val );
	if ( id_ ) {
		ret_val->set_mandatory( true );
	}
	
 	(*LOG(LOG_NOTICE,"user"))  << "client address : "
 				   << get_cookie()
 				   << std::endl;
 
	return ret_val->_this();	
}

types::boolean_obj_ptr
user_i::disabled(){
	types::boolean_obj_i *ret_val = new types::boolean_obj_i();
	disabled_->observe( ret_val );
	return ret_val->_this();
}

permissions_seq*
user_i::permissions_granted(){
	permissions_seq *seq = new permissions_seq;
	return seq;
}

users::groups_seq*
user_i::groups(){
	users::groups_seq *seq = new  users::groups_seq;
	return seq;
}


CORBA::Boolean
user_i::sync(){
	if ( id_ ) {
		where_.set( id_ );
		row->set_where( where_ );
	}
	bool ret_val =  row->write_values();
	if ( ! id_ ){
 		id_ = sequence_.get();
 	}
 	return ret_val;
}



CORBA::Boolean
user_i::has_perm( modules::entry_ptr module, CORBA::Short perm ){

	//	modules::cache *mc = modules::cache::instance();
	//	modules::entry_i *entry = mc->get_entry( module->id() );

	//	permissions_cache *pcache = permissions_cache::instance();
	//	return pcache->has_perm( this,  );
	return true;
}

int
user_i::curval(){
	return id_;
}

int
user_i::operator=( int value ){
	this->set_id ( value );
	return value;
}


user_i::~user_i(){

}
