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

#include "bc-server/utils/crypt_pass.h"
#include "bc-server/utils/log.h"

#include "omnithread.h"
#include <fstream>
#include <crypt.h>
#include <time.h>
#include <unistd.h>


static omni_mutex rand_buffer_mutex_;
static omni_mutex crypt_mutex_;
static unsigned int current_pos = 0;
static const char *const seedchars = "./0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
static const int buffer_size = 600;
static unsigned char buffer[buffer_size];

static std::string salt();
static bool refresh_pool();

std::string
UTILS::crypt::encrypt( const std::string& crypted_passwd ){
	omni_mutex_lock l( crypt_mutex_ );
	return  ::crypt( crypted_passwd.c_str(), salt().c_str() );
}


bool
UTILS::crypt::compare( const std::string& passwd, const std::string& crypted_passwd ){
	omni_mutex_lock l( crypt_mutex_ );
	return ( ( ::crypt( passwd.c_str(), crypted_passwd.c_str() ) ) == crypted_passwd );
}


// mostly taken from glibc manual section 32.3 :)
std::string
salt(){
	std::string ret_val = "$1$";
	if ( current_pos < 3 ){
		refresh_pool();
	}
	for ( int i = 0; i < 2; i++ ) {
		ret_val += seedchars[ buffer[current_pos-i]  >> 2 ];
		ret_val += seedchars[ ((buffer[current_pos-i] & 3) << 4) | ( buffer[current_pos-(i+1)] >> 4) ];
		ret_val += seedchars[ ((buffer[current_pos-(i+1)] & 0xF) << 2) | (buffer[current_pos-(i+2)] >> 6) ];
		ret_val += seedchars[ buffer[current_pos-(i+2)] & 0x3F ];
		current_pos -= 3;		
	}
	return ret_val;
}


bool
refresh_pool(){
	(*LOG(LOG_NOTICE,"crypt")) << "reading " << buffer_size << " bytes from /dev/urandom" << std::endl;
	std::ifstream rand_dev ("/dev/urandom", std::ios::in | std::ios::binary);
	rand_buffer_mutex_.lock();
	if ( rand_dev.is_open() ){
		for ( int i = 0 ; ( i <= buffer_size ) && rand_dev.good(); i++ ){
			rand_dev >> buffer[i];
		}
	} else {
		(*LOG(LOG_ERR,"crypt")) << "failed to open /dev/urandom" << std::endl;
	}

	current_pos=buffer_size;
	rand_buffer_mutex_.unlock();
	rand_dev.close();
	return true;
}


