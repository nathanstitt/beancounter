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


#ifndef __SQL_PTR_H_FLAG__
#define __SQL_PTR_H_FLAG__

#include "bc-server/sql/sql.h"
#include <omnithread.h>



namespace SQL {
	class sql;

	class sql_ptr {
	public:
		sql_ptr();
		sql_ptr(sql_ptr const &);
		sql& operator*() const;
		sql* operator->() const;
	
		sql* get() const;

		void release();
		~sql_ptr();
	private:
		sql_ptr & operator=(const sql_ptr& ptr);
		sql *handle_;
		unsigned int *count_;
		omni_mutex *count_mutex_;
	};
}

#endif // __SQL_PTR_H_FLAG__
