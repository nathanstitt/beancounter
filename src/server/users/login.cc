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


#include "bc-server/users/login.h"
#include "bc-server/utils/log.h"
#include "bc-server/users/current_user.h"
#include "bc-server/users/user.h"
#include "bc-server/sql/tables/users.h"
#include "bc-server/sql/recordset.h"
#include "bc-server/utils/crypt_pass.h"
using namespace users;

login_i::login_i(){

}

users::user_ptr
login_i::attempt(const char* user, const char* password){

	users::user_ptr ret_val = users::user::_nil();

	typedef utils::tuple< sql::tables::users::login<>,
		sql::tables::users::disabled<>,
		sql::tables::users::password<> > tuple_type;


	sql::tables::users table;
	sql::recordset<tuple_type> rs(table);
	sql::tables::users::login<> where;
	where.set( user );
	rs.exec( &where );
	sql::recordset< tuple_type >::iterator row = rs.begin();
	if ( ! rs.empty() ){ // did we find user in database?
		if ( ! (*row)->field<1>()->get() ) { // is accout not disabled?
// 			if ( utils::crypt::compare( password,(*row)->field<0>()->get() ) ) { // is password correct?
// 				users::user_i *usr = new users::user_i(1);
// 				users::current_user *cu = users::current_user::instance();
// 				cu->login(usr);
// 				usr->_add_ref();
// 				(*LOG(LOG_INFO,"login")) << "New Login for " << user << std::endl;
// 				ret_val = usr->_this();
// 			}
		}
	}

	return ret_val;
}

void
login_i::logout(){
	users::current_user *cu = users::current_user::instance();
	cu->logout();
}

