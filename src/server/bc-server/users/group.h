/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * group.hh - Wed Feb 13 22:33:31 2002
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

#ifndef _USERS_GROUP_H_
#define _USERS_GROUP_H_

#include "bc-corba/beancounter.h"
#include "bc-server/sql/recordset.h"
#include "bc-server/sql/tables/groups.h"
#include "bc-server/types/string_obj.h"
#include "bc-server/types/savable.h"
#include "bc-server/users/permission.h"
#include "bc-server/utils/tree.h"
#include <vector>
#include <string>

namespace users {

	class group_i : public virtual POA_users::group,
			public types::savable_i,
			public utils::tree<group_i>
	{
	public:
		//! create object with values taken from database key id
		group_i( int id );
		//! create blank object
		group_i();
		//! groups unique id number
		CORBA::Long id();
		//! return name of group
		types::string_obj_ptr name();
		//! return description of group
		types::string_obj_ptr description();
		//! return users belonging to group
		users::users_seq* users_belonging();
		//! sequence of users who are admins for this group
		users::users_seq* administrators();
		//! list of permissions this group holds 
		permissions_seq* permissions_granted();
		//! add user to group
		CORBA::Boolean add_user(users::user_ptr user);
		//! remove user from group
		CORBA::Boolean del_user(users::user_ptr user);
		//! create a new user in this group
		user_ptr create_user();
		//! save object state to database
		virtual CORBA::Boolean sync();
		//! return current value of database id
		virtual int curval();
		//! set object state to refer to database key id
		int operator=( int id );
		//! dtor
		virtual ~group_i();
	private:
		// utility method to initialize state
		inline void read_values();
		// utility method to call whenever id is set
		inline void set_id( int new_value );

		int id_;
	
		// various database fields used
		typedef utils::tuple<
			sql::tables::groups::name<types::string_obj_i>,
			sql::tables::groups::description<types::string_obj_i> 
		> tuple_type;

		sql::recordset<tuple_type> rs;
		sql::row<tuple_type> *row;

		sql::tables::groups::groups_seq<> sequence_;
		sql::tables::groups::id<> where_;

		sql::tables::groups::name<types::string_obj_i> *name_;
		sql::tables::groups::description<types::string_obj_i> *description_;
	};




}


#endif // _USERS_GROUP_H_
