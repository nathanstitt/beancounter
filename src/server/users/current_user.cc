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
#include <sys/types.h>
#include <unistd.h>

const time_t auto_logout_value = 86400;
using namespace USERS;

static current_user* pinstance = 0;
static omni_mutex current_user_mutex;


current_user::login_info::login_info() : 
	login_time( 0 ),
	user( 0 )
{

}

current_user*
current_user::instance(){
	if (pinstance == 0){  // is it the first call?
		pinstance = new current_user; // create sole instance
	}
	return pinstance;
}



user_i*
current_user::user(){
	user_i *ret_val = 0;
 	hash_type::iterator it = this->cur_user();
	if ( users_hash_.end() != it ) {
		if ( (*it).second.login_time > ( time(NULL) - auto_logout_value ) ) {
			ret_val = (*it).second.user;
		}
	}
	return ret_val;
}


bool
current_user::logout(){
	hash_type::iterator it = this->cur_user();
	bool ret_val = false;
	if ( users_hash_.end() != it ) {
		omni_mutex_lock l( current_user_mutex );
		(*it).second.user->_remove_ref();
		users_hash_.erase( it );
		ret_val = true;
	}
	return ret_val;
}

bool
current_user::login_user(user_i *user){
	omni_mutex_lock l( current_user_mutex );
	bool ret_val = false;
	hash_type::iterator it = this->cur_user();
	if ( users_hash_.end() == it ) {
		login_info li;
		li.user = user;
		li.login_time = time(NULL);
		users_hash_ [  get_cookie() ] = li;
		ret_val = true;
	}
	return ret_val;
}

void
current_user::reclaim_entries() {
	omni_mutex_lock l( current_user_mutex );
	for ( hash_type::iterator it = users_hash_.begin(); users_hash_.end() != it; it++ ){
		if ( (*it).second.login_time < ( time(NULL) - auto_logout_value ) ) {
			(*it).second.user->_remove_ref();
			users_hash_.erase( it );
		}
	}
}

current_user::hash_type::iterator
current_user::cur_user(){
	omni_mutex_lock l( current_user_mutex );
	hash_type::iterator ret_val;
	ret_val = users_hash_.find( get_cookie() );
	return ret_val;
}



current_user::current_user(){
	
}
