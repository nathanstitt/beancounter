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


#include "bc-server/types/boolean_obj.h"

using namespace types;

boolean_obj_i::boolean_obj_i ( const std::string& label ) :
	base_i( label ),
	value_( false )
{

}


boolean_obj_i::boolean_obj_i (  CORBA::Boolean val,
				const std::string& label ) :
	base_i( label ),
	value_( val )
{

}


CORBA::Boolean
boolean_obj_i::get (){
	return value_;
}

CORBA::Boolean
boolean_obj_i::set (CORBA::Boolean val){
	bool ret_val = false;
	if ( ! this->is_read_only() ) {
		value_=val;
		ret_val = true;
	}
	return ret_val;
}

CORBA::Boolean
boolean_obj_i::operator=(const CORBA::Boolean value){
	value_=value;
	return value;
}


CORBA::Boolean
boolean_obj_i::curval(){
	return value_;
}

boolean_obj_i::~boolean_obj_i(){

}
