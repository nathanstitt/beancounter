/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/* 
 * sql_ptr.hh - Thu Aug 30 15:08:03 2001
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


#ifndef _UTILS_CONFIG_PTR_H_
#define _UTILS_CONFIG_PTR_H_

#include "bc-server/utils/config_file.h"
#include "bc-server/utils/xml/node.h"

namespace utils {
	//! a simple class using the auto_ptr idiom to ensure only
	//! a single thread has exclusive use of the singleton config file class
	class config_ptr {
	public:
		//! ctor
		config_ptr();
		//! dref operator
		config_file& operator*() const;
		//! allow use as if was a pointer to
		//! the config class
		config_file* operator->() const;
		//! release the config class,
		//! DO NOT call this and then attempt 
		//! further usage, as a segfault
		//! will occur ( config pointer is set to 0 )
		void release();
		//! dtor
		~config_ptr();
	private:
		config_ptr(const config_ptr&);
		config_ptr & operator=(const config_ptr&);
		config_file *file_;
	};
}

#endif // _UTILS_CONFIG_PTR_H_
