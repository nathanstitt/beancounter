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
#include "bc-server/users/group_cache.h"
#include "bc-server/utils/hash_map.h"

#include "bc-corba/beancounter.h"

#include <functional>

namespace users {
	class permission_i;
	class group_i;
	class permissions_cache {
		friend class ::utils::initialize_objects;
	public:
		// instance to our singleton class
		static permissions_cache* instance();

		bool has_perm( users::user_i *user, const std::string& module,const perms::perm_code& permission );
		utils::tree<permission_i*>* root_perm();

		utils::tree<permission_i*>* get_perm( int perm_id );
		utils::tree<permission_i*>* get_perm( const modules::mcode& module_code, const perms::perm_code& perm_code );
		bool remove_perm( const int group_id,const modules::mcode& module_code,const perms::perm_code& perm_code);
		bool remove_perm( const int group_id, utils::tree<permission_i*>* perm );
		bool add_perm_to_group( const int group_id, utils::tree<permission_i*>* perm);
		bool read_perms();
	private:
		struct callback : ::utils::callback {
			bool shutdown();
			callback* clone() const;
			std::string name() const;
		};

		//! init the cache
		static bool initialize();

		// struct to hold our permissions in untill we can get them mapped into our perms_hash_
		struct perm_st {
			int id;
			int parent;
			int i_code;
			std::string code;
			users::permission_i * p;
		};
		typedef std::vector< utils::tree<permission_i*>* > group_perms_type;

		// type of hash map that holds our group ids -> vector of permissions they have
		typedef gnu::hash_map<int,group_perms_type*, gnu::hash<int>, gnu::equal_to<int> > groups_hash_type;
		groups_hash_type     	groups_hash_;

		// type of hash map that holds our absolute perm id -> their location in our perm tree
		typedef gnu::hash_map< int ,  utils::tree<permission_i*>*, gnu::hash<int>, gnu::equal_to<int> > perms_hash_type;
		perms_hash_type    	perms_hash_;

		// type of hash map that holds our perm module id -> their location in our perm tree
		typedef gnu::hash_map<perms::perm_code,  utils::tree<permission_i*>*, gnu::hash<int>, gnu::equal_to<int> > perms_module_hash_type;

		// type of hash map that holds our modules code -> perm hash map above
		typedef gnu::hash_map<std::string, perms_module_hash_type*, utils::str_hash > modules_hash_type;
		modules_hash_type   	modules_hash_;

		group_perms_type* groups_perms( const int group_id );

		// the root of the permission tree
		utils::tree<permission_i*> *root_;

		// read our groups from database and stuff 'em into our groups_hash_
		void map_groups();

		// insert our permissions into the tree
		void map_tree ( std::vector<perm_st*>& v_perms );

		utils::tree<permission_i*>* find_perm( int perm );
		utils::tree<permission_i*>* find_perm( const std::string& module,const perms::perm_code& permission );
		utils::tree<permission_i*>* find_perm( perms_module_hash_type* module_hash, perms::perm_code perm_code );

		perms_module_hash_type* find_module(const std::string& module);

		bool check_perm( users::group_i *group,utils::tree<permission_i*> *perm );
		bool check_perm( utils::tree<permission_i*> *perm);
		bool check_perm( users::user_i *user,utils::tree<permission_i*> *perm);
		bool remove_perm(group_perms_type* group_perms,utils::tree<permission_i*>* perm);
	
		permissions_cache();
	};
}


#endif // _USERS_PERMISSIONS_CACHE_H_
