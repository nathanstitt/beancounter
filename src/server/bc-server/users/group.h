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

#include <vector>
#include <string>

namespace USERS {

	class group_i : public virtual POA_USERS::group,
			public TYPES::savable_i
	{
	public:
		//! create object with values taken from database key id
		group_i( int id );
		//! create blank object
		group_i();
		//! return name of group
		TYPES::string_obj_ptr name();
		//! return description of group
		TYPES::string_obj_ptr description();
		//! return users belonging to group
		USERS::users_seq* users_belonging();
		//! list of permissions this group holds 
		permissions_seq* permissions_granted();
		//! add user to group
		CORBA::Boolean add_user(USERS::user_ptr user);
		//! remove user from group
		CORBA::Boolean del_user(USERS::user_ptr user);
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
			SQL::TABLES::groups::name<TYPES::string_obj_i>,
			SQL::TABLES::groups::description<TYPES::string_obj_i> 
		> tuple_type;

		SQL::recordset<tuple_type> rs;
		SQL::row<tuple_type> *row;

		SQL::TABLES::groups::groups_seq<> sequence_;
		SQL::TABLES::groups::id<> where_;

		SQL::TABLES::groups::name<TYPES::string_obj_i> *name_;
		SQL::TABLES::groups::description<TYPES::string_obj_i> *description_;
	};




}


#endif // _USERS_GROUP_H_
