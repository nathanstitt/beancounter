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


#ifndef _TYPES_SHORT_OBJ_H_
#define _TYPES_SHORT_OBJ_H_

#include "bc-corba/beancounter.h"
#include "bc-server/types/base.h"
#include <string>

namespace TYPES {
	class short_obj_i : public virtual POA_TYPES::short_obj,
			    public TYPES::base_i {
	public:
		
		short_obj_i( CORBA::Short value,
			     const std::string& label="Small Number" );

		short_obj_i( const std::string& label="Small Number" );
		//! set value
		virtual bool set(const CORBA::Short val);
		//! get value
		virtual CORBA::Short get();	
		//! assign value to value
		CORBA::Short operator=(const CORBA::Short value);
		//! get current value
		CORBA::Short curval();
		virtual ~short_obj_i();
	private:
		CORBA::Short value_;
	};
}

#endif // _TYPES_SHORT_OBJ_H_
