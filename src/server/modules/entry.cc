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

}

entry_i::entry_i( const std::string& label ) :
	savable_i ( label ),
	id_( 0 )
{

}


int
entry_i::id(){
	return id_;
}

CORBA::Boolean 
entry_i::sync(){
	return true;
}

MODULES::mcode
entry_i::code(){
	return CORBA::string_dup("AS");
}

TYPES::string_obj_ptr
entry_i::name(){
	TYPES::string_obj_i *as = new TYPES::string_obj_i("ADSF");
	return as->_this();
}

TYPES::string_obj_ptr
entry_i::description(){
	TYPES::string_obj_i *as = new TYPES::string_obj_i("ADSF");
	return as->_this();
}

int
entry_i::operator = (int val){
	id_=val;
}

entry_i::~entry_i(){

}
