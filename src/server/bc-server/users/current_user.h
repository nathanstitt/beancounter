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



#ifndef _USERS_CURRENT_USER_H_
#define _USERS_CURRENT_USER_H_

#include "bc-server/users/user.h"
#include "bc-server/utils/hash_map.h"
#include "bc-server/utils/misc_functors.h"

#if (defined (__GNUC__) && (__GNUC__ < 3))
#include <hash_map>
#else
#include <ext/hash_map>
#endif

#include <omnithread.h>

namespace USERS {
	class current_user {
		struct login_info {
			login_info();
			time_t login_time;
			user_i *user;
		};
		typedef gnu::hash_map< std::string, login_info, UTILS::str_hash> hash_type;
	public:
		static current_user* instance();
		user_i* user();
		bool logout();
		bool login_user(user_i *user);
		void reclaim_entries();
	private:
		hash_type::iterator cur_user();
		current_user();
		current_user( const current_user& );
		hash_type users_hash_;
	};
}


#endif // _USERS_CURRENT_USER_H_
