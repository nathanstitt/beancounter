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


#include "bc-server/users/manufacture.h"
#include "bc-server/users/current_user.h"
#include "bc-corba/perms.h"

using namespace users;

user_ptr
manufacture_i::create_user(){
	user_ptr ret_val = users::user::_nil();
	users::current_user *cu = users::current_user::instance();

	user_i *user = cu->user();
	if ( user ) {
		// if ( user->has_perm( perms::core::code,perms::core::users::add::id ) ){
// 			user_i *new_user = new user_i();
// 			new_user->set_mandatory( true );
// 			ret_val =  new_user->_this();
//
//		}
	}
	return ret_val;
}
