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


#include "bc-server/users/current_user.h"
#include "bc-server/utils/log.h"
#include "bc-server/utils/user_cookie.h"
//#include <sys/types.h>
//#include <unistd.h>

const int auto_logout = 86400;
using namespace USERS;

static current_user* pinstance = 0;
static omni_mutex current_user_mutex;

current_user*
current_user::instance(){
	if (pinstance == 0){  // is it the first call?
		pinstance = new current_user; // create sole instance
	}
	return pinstance;
}


current_user::current_user(){

}


user_i*
current_user::cur_user(){
	user_i* ret_val = 0;
	current_user_mutex.lock();
	hash_type::iterator it = user_current_user_.find( get_cookie() );
        if ( it != user_current_user_.end() ){
		login_info li =(*it).second;
		if ( li.login_time > 86400
                ret_val = (*it).second;
        }
	current_user_mutex.unlock();
	return ret_val;
}

bool
current_user::set_user(user_i *user){
	current_user_mutex.lock();
	bool ret_val = user_current_user_.count( getpid() );
	user_current_user_ [ getpid() ] = user;
	current_user_mutex.unlock();
	return ret_val;
}
