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

using namespace MODULES;

entry_i::entry_i( int id, const std::string& label ) :
	savable_i ( label ),
	id_(id)
{
	where_.set_value( id_ );

	mr.add_field(code_);
	mr.add_field(name_);
	mr.add_field(description_);

	mr.get_values(where_);

	name_.string_set("Resas");
}

entry_i::entry_i( const std::string& label ) :
	savable_i ( label ),
	id_( 0 )
{
	mr.add_field(code_);
	mr.add_field(name_);
	mr.add_field(description_);

	mr.set_sequence(sequence_);
}


int
entry_i::id(){
	return id_;
}

CORBA::Boolean 
entry_i::sync(){
	std::cout << "Sync()\n";
	return mr.write_values();
}

MODULES::mcode
entry_i::code(){
	return CORBA::string_dup( "AS" );
}

TYPES::string_obj_ptr
entry_i::name(){
	TYPES::string_obj_i *ret_val = new TYPES::string_obj_i("Name");
	name_.set_notify( ret_val );

	return ret_val->_this();
}

TYPES::string_obj_ptr
entry_i::description(){
	TYPES::string_obj_i *ret_val = new TYPES::string_obj_i("Description");
	description_.set_notify( ret_val );
	return ret_val->_this();
}

int
entry_i::operator = (int val){
	id_=val;
	mr.get_values(where_);
}

entry_i::~entry_i(){

}
