/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * types-base.hh - Sat Feb 23 18:28:22 2002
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

#ifndef __TYPES_MULTI_CHOICE_STRING_H__
#define __TYPES_MULTI_CHOICE_STRING_H__

#include <string>
#include "bc-server/types/multi_choice.h"
#include "bc-corba/beancounter.h"


namespace TYPES {
	class multi_choice_string_i :
		public virtual POA_TYPES::multi_choice_string,
		public multi_choice_i
	{
	public:

		multi_choice_string_i( const std::string& label="Multi-Choice String" );

		virtual CORBA::Boolean add (const char* name)=0;

		virtual CORBA::Boolean remove(const char* name)=0;
		
		//! return all values from database table country
		virtual string_seq * options()=0;

		virtual  ~multi_choice_string_i();
	};
}

#endif // __TYPES_MULTI_CHOICE_STRING_H__
