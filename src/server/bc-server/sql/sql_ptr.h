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


#ifndef _SQL_SQL_PTR_H_
#define _SQL_SQL_PTR_H_

#include "bc-server/sql/rdms.h"
#include <omnithread.h>


namespace sql {

	//! a simple class using the shared_ptr idiom, however
	//! instead of deleting the underlying pointer to a
	//! sql class this calles ->release() on it,
	class sql_ptr {
	public:
		//! ctor
		sql_ptr();
		//! copy ctor
		sql_ptr(sql_ptr const &);
		//! dref operator
		rdms& operator*() const;
		//! allow use as if was a pointer to
		//! the sql class
		rdms* operator->() const;
		//! release the sql class,
		//! DO NOT call this and then attempt 
		//! further usage, as a segfault
		//! will occur ( sql pointer is set to 0 )
		void release();
		//! dtor
		~sql_ptr();
	private:
		sql_ptr & operator=(const sql_ptr& ptr);
		rdms *handle_;
		unsigned int *count_;
		omni_mutex *count_mutex_;
	};
}

#endif // _SQL_SQL_PTR_H_
