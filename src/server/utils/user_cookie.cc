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


#include "bc-server/utils/user_cookie.h"



extern omni_thread::key_t cookie_key;

utils::user_cookie::user_cookie(const char * const client) : 
	client_ ( new char [strlen(client)+1] )
{
	int x = 0;
	for ( int i = strlen(client)-1; i>=0; i-- ) {
		client_[ x ] = client[ i ];
		x++;
	}
	client_[x] ='\0';
}

utils::user_cookie::~user_cookie() { 
	delete[] client_;
};

char *
utils::user_cookie::cookie() {
	return client_;
}


std::string
get_cookie(){
	return std::string ( ((utils::user_cookie*)omni_thread::self()->get_value(cookie_key))->cookie() );
}



CORBA::Boolean
cookie_interceptor(omni::omniInterceptors::serverReceiveRequest_T::info_T& info) {
	omni_thread::self()->set_value(cookie_key, new
				       utils::user_cookie(((omni::giopStrand&)info.giop_s).connection->peeraddress()   ) );
        return true;
}
