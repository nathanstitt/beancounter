/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * date.cc - Wed Jan  9 14:55:26 2002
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



#include "bc-server/types/date_obj.h"
#include <time.h>

using namespace TYPES;

date_obj_i::date_obj_i( CORBA::Long value,
			const std::string& label ) :
	base_i( label ),
	value_( value ) 
{
}


date_obj_i::date_obj_i( const std::string& label ) :
	base_i( label ),
	value_( 0 )
{
}

CORBA::Long
date_obj_i::get () {
	return value_;
}

CORBA::Boolean
date_obj_i::set(CORBA::Long val) {
	bool ret_val = false;
	if ( ! this->is_read_only() ) {
		value_=val;
		ret_val = true;
	}
	return ret_val;
}


char* 
date_obj_i::format(const char* format) {
	struct tm* t;
	char buf[100];
	t = localtime(&value_);
	strftime(buf,sizeof(buf), format, t);
	return CORBA::string_dup(buf);
}



char*
date_obj_i::default_format() {
	return this->format("%Y %m %d");
}


CORBA::Long
date_obj_i::operator=(const CORBA::Long value){
	value_=value;
	return value;
}


CORBA::Long
date_obj_i::curval(){
	return value_;
}

date_obj_i::~date_obj_i(){

}
