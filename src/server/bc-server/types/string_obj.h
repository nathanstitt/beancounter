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


#ifndef _TYPES_STRING_OBJ_H_
#define _TYPES_STRING_OBJ_H_

#include "bc-corba/beancounter.h"
#include "bc-server/types/base.h"
#include <string>

namespace TYPES {
	//! class to hold a string value
	class string_obj_i : 
		public virtual POA_TYPES::string_obj,
		public TYPES::base_i
	{
	public:
		//! ctor
		string_obj_i( const std::string& label="String Value" );
		//! return string value
		virtual char* get();
		//! set string
		virtual bool set( const char* val );
		//! set string to value
		std::string operator=(const std::string &value);
		//! return current value of string
		std::string curval();
		//! dtor
		virtual ~string_obj_i();
	private:
		// copy and assignment not allowed
		string_obj_i(const string_obj_i &);
		void operator=(const string_obj_i &);
		std::string value_;

	};
}

#endif // _TYPES_STRING_OBJ_H_
