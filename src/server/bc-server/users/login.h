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

#ifndef _USERS_LOGIN_H_
#define _USERS_LOGIN_H_

#include "bc-corba/beancounter.h"
#include "bc-server/types/ref_counted.h"

namespace users {

	class login_i : 
		public virtual POA_users::login 
	{

	public:
		//! Attempt login.  On success return an user object, on failure return nil reference
		users::user_ptr attempt (const char* user, const char* password);
		void logout();
		login_i();
	private:

	};

}

#endif // _USERS_LOGIN_H_
