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



#include "bc-server/modules/entry.h"
#include "bc-server/utils/log.h"

using namespace modules;

entry_i::entry_i( int id ) :
	savable_i ( "" ),
	rs( sql::tables::modules() )
{
	this->set_id( id );
}

entry_i::entry_i() :
	savable_i ( "New Module Entry" ),
	id_( 0 ),
	rs( sql::tables::modules() )
{
	rs.add_row();
	this->read_values();
	row->set_sequence(sequence_);
}

void
entry_i::read_values(){
	if ( ! rs.empty() ){
		row = * ( rs.begin() );
		code_ 	      = row->field<0>();
		name_ 	      = row->field<1>();
		description_  = row->field<2>();
	} else {
		(*LOG(LOG_ERR,"modules::entry")) << "Failed to read values" << std::endl;
	}
}


void
entry_i::set_id(int value){
	id_ = value;
	where_.set( id_ );
	rs.exec( &where_ );
	this->read_values();
	std::string label("Module ");
	label += name_->string_get();
	this->set_label( label );
}

CORBA::Long
entry_i::id(){
	return id_;
}

CORBA::Boolean
entry_i::is_active(){
	return is_active_;
}

bool
entry_i::set_active( bool value ){
	is_active_ = value;
	return true;
}

CORBA::Boolean 
entry_i::sync(){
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

std::string
entry_i::module_code(){
	return code_->string_get();
}


modules::mcode
entry_i::code(){
	return CORBA::string_dup( code_->string_get().c_str() );
}

types::string_obj_ptr
entry_i::name(){
	types::string_obj_i *ret_val = new types::string_obj_i("Name");
	name_->observe( ret_val );
	return ret_val->_this();
}

types::string_obj_ptr
entry_i::description(){
	types::string_obj_i *ret_val = new types::string_obj_i("Description");
	description_->observe( ret_val );
	return ret_val->_this();
}

int
entry_i::operator = (int id){
	id_=id;
	where_.set( id_ );
	this->read_values();
	return id;
}

int
entry_i::curval(){
	return id_;
}

entry_i::~entry_i(){

}
