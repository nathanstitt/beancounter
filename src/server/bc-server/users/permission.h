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

#ifndef __PERMISSIONS_PERMISSION_H__
#define __PERMISSIONS_PERMISSION_H__

#include "bc-server/types/string_obj.h"
#include "bc-server/types/savable.h"
#include "bc-server/modules/entry.h"
#include "bc-corba/beancounter.h"
#include "bc-server/sql/recordset.h"
#include "bc-server/sql/tables/permissions.h"
#include "bc-server/utils/tree.h"
#include <string>
#include <vector>
#include "bc-server/users/permissions_cache.h"

namespace users {
	class permission_i : public virtual POA_users::permission,
			     public types::savable_i
	{
		friend class permissions_cache;
	public:
		//! initialize from database with id
 		permission_i( int id );
		//! create blank record
		permission_i();
		//! unique id number
		CORBA::Long id();
		//! return module that holds this permission
		modules::entry_ptr module_defining();
		//! the permissions code
		perms::perm_code perm_code();
		//! the node that the permission refers to
		utils::tree<permission_i*>* get_node();
		//! returns the permissions parent
		users::permission_ptr parent();
		//! returns the groups that have this permission
		users::groups_seq* groups_having();
		//! returns the users that have this permission
		users::users_seq* users_having();
		//! return a sequence of permissions that are children of this
		permissions_seq* child_permissions();
		//! reparent the permission to have a different parent
		CORBA::Boolean reparent( permission_ptr parent );
		//! add a group to this permission
		CORBA::Boolean add_group(users::group_ptr group);
		//! remove the group from this permission
		CORBA::Boolean del_group( users::group_ptr group );
		//! return the name
		types::string_obj_ptr name();
		//! return the description
		types::string_obj_ptr description();
		//! assign the permission to use database id 
		int operator=( int id );
		//! return the database id the permission refers to
		virtual int curval();
		//! save permission state to database
		virtual CORBA::Boolean sync();
	protected:
		//! set the node that the permission refers to
		bool set_node( utils::tree<permission_i*> *node );
	private:
		// remove group from all children
		bool remove_group_from_children( permission_i *perm,const users::group_ptr& group );
		// utility method to initialize state
		inline void read_values();
		// utility method to call whenever id is set
		inline void set_id( int new_value );
		
		// various database fields used
		typedef utils::tuple<
			sql::tables::permissions::code<>,
			sql::tables::permissions::name<types::string_obj_i>,
			sql::tables::permissions::description<types::string_obj_i> 
		> tuple_type;

		sql::recordset<tuple_type> rs;
		sql::row<tuple_type> *row;

		sql::tables::permissions::code<> *code_;
		sql::tables::permissions::name<types::string_obj_i> *name_;
		sql::tables::permissions::description<types::string_obj_i> *description_;

		sql::tables::permissions::id<> where_;
		sql::tables::permissions::permissions_seq<> sequence_;
		
		int id_;

		utils::tree<permission_i*> *node_;

	};
}


#endif // __USERS_PERMISSION_H__
