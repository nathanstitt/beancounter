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

#ifndef _TYPES_MULTI_CHOICE_H_
#define _TYPES_MULTI_CHOICE_H_

#include "bc-server/types/base.h"
#include "bc-corba/beancounter.h"


namespace TYPES {
	class multi_choice_i :
		public virtual POA_TYPES::multi_choice_string,
		public base_i  {
	public:
		multi_choice_i( const std::string& label="Multi-Choice" );

		//! option that should be initially selected
		virtual CORBA::Long selected();
		bool set_selected( CORBA::Long index );

		//! set to option
		virtual CORBA::Boolean set(const char* option)=0;

		//! is user allowed to add options to list?
		CORBA::Boolean allow_add();
		bool set_allow_add(bool val);

		//! is user allowed to remove options from list?
		CORBA::Boolean allow_remove();
		bool set_allow_remove(bool val);

		virtual ~multi_choice_i();
	private:
		bool allow_remove_;
		bool allow_add_;
		CORBA::Long selected_;
	};
}

#endif // _TYPES_MULTI_CHOICE_H_
