/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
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

#ifndef _UTILS_USER_COOKIE_H_
#define _UTILS_USER_COOKIE_H_

// For interceptors
#include <omniORB4/omniInterceptors.h>
#include "omnithread.h"

// Specifically for use of info in giop_s in
// serverReceiveRequest_T::info_T
#include <omniORB4/internal/giopStrand.h>
#include <omniORB4/internal/giopStream.h>
#include <omniORB4/internal/GIOP_S.h>


#include <string>

//! get the users ( hopefully ) unique string identifiying them
extern std::string get_cookie();

extern bool cookie_interceptor(omni::omniInterceptors::serverReceiveRequest_T::info_T& info);

namespace utils {
	//! class to hold our per thread data for putting the cookie string into
	struct user_cookie : public omni_thread::value_t {
		user_cookie(const char * const client);
		virtual ~user_cookie();
		char *cookie();
	private:
		char *client_;
	};
}

#endif // _UTILS_USER_COOKIE_H_
