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



#ifndef _USERS_USER_H_
#define _USERS_USER_H_

#include "bc-server/types/savable.h"
#include "bc-server/types/date_obj.h"
#include "bc-server/types/string_obj.h"
#include "bc-server/types/boolean_obj.h"
#include "bc-server/sql/tables/users.h"
#include "bc-server/sql/recordset.h"
#include "bc-server/utils/tuples.h"



namespace USERS {

	class user_i :
		public virtual POA_USERS::user,
                public TYPES::savable_i
	{
	public:
		user_i( int id );
		user_i();

		//! Date user last logged in
		virtual TYPES::date_obj_ptr last_login();
		//! Date account was created.
		virtual TYPES::date_obj_ptr created_on();
		//! user's login
		virtual TYPES::string_obj_ptr login();
		//! Password TYPES::string_obj_ptr
		virtual TYPES::string_obj_ptr  password();
		/*! is account active.  For various reasons, administrators may wish to 
		  temporarily deactivate accounts rather than outright deleting them.
		  If account is deactivated the user will be unable to login, or
		  do anything else with the system. */
		virtual TYPES::boolean_obj_ptr disabled();
		//! list of permissions account holds 
		virtual permissions_seq* permissions_granted();
		//! list of groups account belongs to
		virtual USERS::groups_seq* groups();
		//! save object state to database
		virtual CORBA::Boolean sync();
		//! check a single permission for validity on the user's account
		CORBA::Boolean has_perm(const char* mod, CORBA::Short perm);
		//! is password valid for this account?
		bool is_password_valid( const std::string &password );

		virtual int curval();
		int operator=( int value );

		virtual ~user_i();
	private:
		// utility method to initialize state
		inline void read_values();
		// utility method to call whenever id is set
		inline void set_id( int new_value );
		int id_;
	
		// various database fields used
		typedef utils::tuple<
			SQL::TABLES::users::last_login<TYPES::date_obj_i>,
			SQL::TABLES::users::created_on<TYPES::date_obj_i>,
			SQL::TABLES::users::login<TYPES::string_obj_i>,
			SQL::TABLES::users::disabled<TYPES::boolean_obj_i>,
			SQL::TABLES::users::password<TYPES::string_obj_i>
		> tuple_type;

		SQL::recordset<tuple_type> rs;
		SQL::row<tuple_type> *row;

 		SQL::TABLES::users::id<> where_;
 		SQL::TABLES::users::users_seq<> sequence_;

 		SQL::TABLES::users::last_login<TYPES::date_obj_i> 	*last_login_;
 		SQL::TABLES::users::created_on<TYPES::date_obj_i> 	*created_on_;
 		SQL::TABLES::users::login<TYPES::string_obj_i> 		*login_;
 		SQL::TABLES::users::disabled<TYPES::boolean_obj_i> 	*disabled_;
 		SQL::TABLES::users::password<TYPES::string_obj_i> 	*password_;
	};
}

#endif // _USERS_USER_H_
