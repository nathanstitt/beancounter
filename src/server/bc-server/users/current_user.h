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
	public:
		//! return single instance of singlton class
		static current_user* instance();
		//! return user that is currently logged in
		user_i* user();
		//! logout user
		bool logout();
		//! login user
		bool login(user_i *user);
		//! reclaim lost entries from misbehaved clients that
		//! fail to call logout before disconnecting
		void reclaim_entries();
	private:
		// struct to hold info on user login time
		struct login_info {
			login_info();
			time_t login_time;
			user_i *user;
		};
		// has defintiion
		typedef gnu::hash_map< std::string, login_info, utils::str_hash> hash_type;
		hash_type users_hash_;
		// current user
		hash_type::iterator cur_user();
		// ctor
		current_user();
		// dissallow copy
		current_user( const current_user& );
	};
}


#endif // _USERS_CURRENT_USER_H_
