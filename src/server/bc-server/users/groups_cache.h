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


#ifndef _USERS_GROUP_CACHE_H_
#define _USERS_GROUP_CACHE_H_

#include <map>
#include <list>

#include "bc-server/utils/hash_map.h"
#include "bc-server/users/user.h"
#include "bc-server/utils/signals.h"
#include "bc-server/users/group.h"

namespace users{
	class group_i;
	class groups_cache {
		friend class ::utils::initialize_objects;

	public:
		typedef std::list<group_i*> group_container; //users_groups_type;
		typedef std::list<int> user_container;

		//! return single instance of singleton
		static groups_cache* instance();

		//! get all groups user belongs to
		group_container users_groups( user_i *user );

		//! get group represented by database id
		group_i* get_group( int group_id );

		//! get users who are admins on group
		user_container user_admins( int group_id );

		//! return all groups known to system
		group_container all_groups();

		// add group to user
		bool add_group_to_user( int user,group_i* group );

		//! add a group
		bool add_group( group_i *group );
		~groups_cache();
	private:
		struct callback : ::utils::callback {
			bool shutdown();
			callback* clone() const;
			std::string name() const;
		};

		//! init the cache
		static bool initialize();

		// hash to hold mapping of user id -> groups they belong to
		typedef gnu::hash_multimap<int,group_i*, gnu::hash<int>, gnu::equal_to<int> > user_hash_type;
		user_hash_type user_hash_;

		// hash to hold mappings of user id -> groups they are admins of
		typedef gnu::hash_multimap<int,group_i*, gnu::hash<int>, gnu::equal_to<int> > user_admin_hash_type;
		user_admin_hash_type user_admin_hash_;

		// hash to hold mappings of group id -> users who manage them
		typedef gnu::hash_multimap<int,int, gnu::hash<int>, gnu::equal_to<int> > group_admin_hash_type;
		group_admin_hash_type group_admin_hash_;

		// hash to hold mapping of database id -> group
		typedef gnu::hash_map<int,group_i*, gnu::hash<int>,gnu::equal_to<int> > group_hash_type;
		group_hash_type group_hash_;

		group_i *root_group_;

		// load all groups from database
		void load_groups();
		// load user to group mappings
		void load_user_group_mappings();
		// load admin to group mappings
		void load_admin_mappings();

		// hashes

		// ctor
		groups_cache();
		// disallow copies
		groups_cache( const groups_cache& );
	};
}


#endif //  _USERS_GROUP_CACHE_H_
