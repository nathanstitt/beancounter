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
	//! our base type, holds attributes common to most if not all corba based objects
	class base_i :
		public virtual POA_TYPES::base,
		public PortableServer::RefCountServantBase  {
	public:
		//! ctor, sets label to a very default value
		base_i( const std::string& label="Default Label" );
		//! is object read only?
		CORBA::Boolean 	is_read_only();
		//! is it linked, ie. can it be modified witout also
		//! inadvertantly modifing other records
		CORBA::Boolean 	is_linked();
		//! must this object be set to a value
		CORBA::Boolean 	is_mandatory();

		//! set mandatory value to val
		bool 	set_mandatory(const bool val);
		//! set linked value to val
		bool 	set_linked(const bool val);
		//! set readonly value to val
		bool 	set_read_only(const bool val);
		//! set error value
		bool set_error( const ERRORS::type val );
		//! retrieve objects error value
		ERRORS::type error();
		//! set label
		bool set_label( const std::string& label );
		//! get label
		char* label();
		//! set field that is notifying this object of
		//! it's value.  When object is destroyed, it
		//! will call field->unset_notify() to inform
		//! it not to call us any longer
		void set_field( SQL::base_field *field );
		//! field has went away, therefore it's not safe to
		//! call field->unset_notify() any longer
		void unset_field();
		//! dtor
		virtual ~base_i();

		
		//!
		virtual void _add_ref();
		virtual void _remove_ref();

	private:
		// copy and assignment not allowed
		base_i(const base_i &);
		void operator=(const base_i &);

		void blank_attribs();

		bool read_only_;
		bool linked_;
		bool mandatory_;

		SQL::base_field *field_;
		omni_mutex in_use_mutex_;
		int number_in_use_;
		ERRORS::type error_;
		std::string label_;
	};

}
#endif // __BC_TYPES_BASE_H__
