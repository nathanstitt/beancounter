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

#include "bc-server/types/string_obj.h"

#include <iostream>
using namespace TYPES;

string_obj_i::string_obj_i ( const std::string& label ) :
	base_i( label )
{
	std::cerr << "New string obj\n";
}

char*
string_obj_i::get (){
	return CORBA::string_dup( value_.c_str() );
}


CORBA::Boolean
string_obj_i::set (const char* val){
	bool ret_val = false;
	if ( ! this->is_read_only() ) {
		// FIXME what should we do here?  
		// I'm unsure as to whether we should call CORBA::String_dup or not.
		// this *seems* to work fine though
		value_=val; 
		ret_val = true;
	}
	return ret_val;
}


void
string_obj_i::operator=(const std::string &value){
	value_=value;
}

std::string
string_obj_i::curval(){
	return value_;
}


string_obj_i::~string_obj_i() {
	std::cerr << "\n" << value_ << " is going away, away, away!" << std::endl;
}
