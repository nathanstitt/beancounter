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





#ifndef _UTILS_CRYPT_PASS_H_
#define _UTILS_CRYPT_PASS_H_

#include <vector>
#include <string>

namespace UTILS {

	class crypt_pass {
	public:
		static crypt_pass* instance();
		std::string encrypt( const std::string& crypted_passwd );
		bool compare( const std::string& passwd, const std::string& crypted_passwd );
	private:
		std::string salt();
		crypt_pass();
		crypt_pass( const crypt_pass& );

		bool refresh_pool();

		std::vector<unsigned char> rand_buffer_;

};





}

#endif // _UTILS_CRYPT_PASS_H_
