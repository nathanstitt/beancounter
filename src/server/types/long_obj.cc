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


#include "bc-server/types/long_obj.h"

using namespace types;

long_obj_i::long_obj_i( CORBA::Long value,
			const std::string& label ) :
	base_i(label),
	value_(value)
{

}

long_obj_i::long_obj_i( const std::string& label ) :
	base_i( label ) 
{

}

bool
long_obj_i::set (const CORBA::Long val){
	bool ret_val = false;
	if ( ! this->is_read_only() ) {
		value_=val;
		ret_val = true;
	} 
	return ret_val;
}

CORBA::Long
long_obj_i::get (){
	return value_;
}



CORBA::Long
long_obj_i::operator=(const CORBA::Long value){
	value_=value;
	return value;
}

CORBA::Long
long_obj_i::curval() {
	return value_;
}

long_obj_i::~long_obj_i(){

}
