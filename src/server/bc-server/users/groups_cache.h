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


#ifndef __USERS_GROUP_CACHE_H__
#define __USERS_GROUP_CACHE_H__

#include <map>
#include <vector>
#include "bc-server/users/group.h"
#include "bc-server/utils/hash_map.h"

//#include "bc-server/users/current-user.hh"

namespace USERS{
	class group_cache {
		typedef gnu::hash_map<int,group_i*, gnu::hash<int>,gnu::equal_to<int> > group_hash_type;
		typedef std::vector<group_i*>* users_groups_type;
		typedef gnu::hash_map<int,users_groups_type, gnu::hash<int>, gnu::equal_to<int> > user_hash_type;
	public:
		static group_cache* instance();
		users_groups_type cug();
		group_i* get_group( int id );
		std::vector<group_i*> all_groups();
	private:
		void load_groups();
		void load_user_group_mappings();


		group_hash_type group_hash_;

		user_hash_type user_hash_;

		group_cache();
		bool add_group_to_user( int user,group_i* group );


	};
}







#endif //  __USERS_GROUP_CACHE_H__
