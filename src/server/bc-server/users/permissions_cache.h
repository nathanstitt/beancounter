/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * cache.hh - Mon Apr 22 19:06:17 2002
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

#ifndef _USERS_PERMISSIONS_CACHE_H_
#define _USERS_PERMISSIONS_CACHE_H_

#include "bc-server/utils/signals.h"
#include "bc-server/utils/tree.h"
#include "bc-server/users/permission.h"
#include "bc-server/users/group.h"
#include "bc-server/users/groups_cache.h"
#include "bc-server/utils/hash_map.h"

#include "bc-corba/beancounter.h"

#include <functional>

namespace users {
	class permission_i;
	class group_i;
	class groups_cache;
	class permissions_cache {
		friend class ::utils::initialize_objects;
	public:
		//! container to hold permission ptrs
		typedef std::list< permission_i* > perms_container;


		//! instance to our singleton class
		static permissions_cache* instance();

		//! return container holding permissions that group has
		perms_container groups_perms( group_i *group );
		//! is group granted permission
		inline bool has_perm( group_i *group,permission_i* perm );
		//! is user granted permission
		inline bool has_perm( users::user_i *user, permission_i *perm );
		//! root permission
		permission_i* root_perm();
		//! get perm that is identified by perm_id
		permission_i* get_perm( int perm_id );
		//! add permission
		bool add_perm( permission_i *perm );
		//! grant group permission
		bool grant_perm_to_group( group_i *group,permission_i *perm );
		//! remove perm from group
		bool remove_perm_from_group( group_i *group, permission_i *perm );
	private:
		struct callback : ::utils::callback {
			bool shutdown();
			callback* clone() const;
			std::string name() const;
		};
		bool add_perm_to_group( group_i *group,permission_i *perm );
		bool is_parent( permission_i *parent, permission_i *perm );


		//! init the cache
		static bool initialize();

		// read our perms from database and stuff 'em into their place in the perm tree
		void read_perms();
		// read our groups from database and stuff 'em into our groups_hash_
		void read_groups();

		permissions_cache();
		~permissions_cache();
		permissions_cache( const permissions_cache& );

		// hash map that holds our group ids -> permissions they have
		typedef gnu::hash_multimap<int,permission_i*, gnu::hash<int>, gnu::equal_to<int> > groups_hash_t;
		groups_hash_t groups_hash_;


		// type of hash map that holds our absolute perm id -> their location in our perm tree
		typedef gnu::hash_map< int , permission_i*, gnu::hash<int>, gnu::equal_to<int> > perms_hash_t;
		perms_hash_t perms_hash_;


		typedef gnu::hash_map< int, permission_i* > module_perms_hash_t;
		typedef gnu::hash_map< int, module_perms_hash_t* > modules_hash_t;
		modules_hash_t modules_hash_;

		// the root of the permission tree
		permission_i *root_perm_;
		
		groups_cache *gc_;

		

	};
}


#endif // _USERS_PERMISSIONS_CACHE_H_
