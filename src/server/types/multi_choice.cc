/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * multi-choice.cc - Wed Feb 27 00:22:44 2002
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


#include "bc-server/types/multi_choice.h"

using namespace TYPES;


multi_choice_i::multi_choice_i( const std::string& label ) :
	base_i( label ),
	allow_remove_( false ),
	allow_add_( false ),
	selected_( 0 )
{
	
}

CORBA::Long
multi_choice_i::selected(){
	return selected_;
}

bool
multi_choice_i::set_selected( CORBA::Long index ){
	selected_ = index;
	return true;
}

CORBA::Boolean
multi_choice_i::allow_add(){
	return allow_add_;
}

CORBA::Boolean
multi_choice_i::allow_remove(){
	return allow_remove_;
}


bool
multi_choice_i::set_allow_add(bool val){
	allow_add_=val;
	return true;
}

bool
multi_choice_i::set_allow_remove(bool val){
	allow_remove_=val;
	return true;
}



multi_choice_i::~multi_choice_i(){ 

}
