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

#ifndef _BC_TYPES_BASE_H_
#define _BC_TYPES_BASE_H_

#include <string>

#include "bc-corba/beancounter.h"
#include "bc-server/sql/base_field.h"

namespace TYPES {
	class base_i :
		public virtual POA_TYPES::base,
		public PortableServer::RefCountServantBase  {
	public:
		base_i( const std::string& label="Default Label" );

		CORBA::Boolean 	is_read_only();
		CORBA::Boolean 	is_linked();
		CORBA::Boolean 	is_mandatory();
		CORBA::Boolean 	is_modified();

		bool 	set_modified(const bool val);
		bool 	set_mandatory(const bool val);
		bool 	set_linked(const bool val);
		bool 	set_read_only(const bool val);

		bool set_error( const ERRORS::type val );
		ERRORS::type error();

		bool set_label( const std::string& label );
		char* label();

		virtual ~base_i();

		void set_field( SQL::base_field *field );
		void unset_field();
	private:
		// copy and assignment not allowed
		base_i(const base_i &);
		void operator=(const base_i &);

		void blank_attribs();

		bool read_only_;
		bool modified_;
		bool linked_;
		bool mandatory_;

		SQL::base_field *field_;

		ERRORS::type error_;
		std::string label_;
	};

}
#endif // __BC_TYPES_BASE_H__
