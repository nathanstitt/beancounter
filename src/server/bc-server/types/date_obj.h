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


#ifndef _types_DATE_OBJ_H_
#define _types_DATE_OBJ_H_

#include "bc-server/types/base.h"
#include "bc-corba/beancounter.h"
#include <string>

namespace types {
	//! class to represent a date
	class date_obj_i : public virtual POA_types::date_obj,
			   public types::base_i
	{
	public:
		//! ctor, set date to unix timestamp value
		date_obj_i( CORBA::Long value,
			    const std::string& label="Date" );
		//! ctor, don't set date, date will default to timestamp 0 ( 1970ish I think )
		date_obj_i( const std::string& label="Date" );
	
		//! get the date as a unix timestamp
		virtual CORBA::Long get();

		//! set the date class
		virtual CORBA::Boolean set(CORBA::Long val);

		//! retrieve the date in the specified format, man date(1) for format.
		virtual char* format(const char* format);

		//! retrieve in default format YYYY-MM-DD
		virtual char* default_format();
		//! assignment operator
		CORBA::Long operator=(const CORBA::Long value);
		CORBA::Long curval();
		virtual ~date_obj_i();
	private:
		CORBA::Long value_;
	};

}

#endif // _types_DATE_OBJ_H_
