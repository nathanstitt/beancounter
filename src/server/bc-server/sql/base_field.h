/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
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


#ifndef _SQL_BASE_FIELD_H_
#define _SQL_BASE_FIELD_H_

#include <string>
#include <omnithread.h>

namespace SQL {
	class base_field {
	public:
		//! return copy of ourselves
		virtual base_field* clone() const = 0;
		//! return new version of ourselves
		virtual base_field* create() const = 0;
		//! lock value, do not allow modification,
		//! eliminates race conditions between calling is_modified() and final()
		void lock();
		//! unlock
		void unlock();
		//! return name of field
		const char* name() const;
		//! return table name field belongs unto.
		const char* table_name() const;
		//! set value of field using a string 
		void string_set(const std::string& value );
		//! get value of field as a string
		std::string string_get() const;
		//! has field value been set?
		bool is_set() const;
		//! has field value been modified
		bool is_modified() const;
		//! return current value of field and set field to not have been modified
		//! beware of race conditions possible between calling is_modified and final()
		//! if lock() is not used.
		std::string final();
		//! set value with string
		std::string operator=(const std::string& value);
		//! use this instead of name as select statement from database
		std::string select_as();
		//! set what should be used for select
		bool set_select_as( const std::string& value );
		//! unset the field to notify, typicaly becouse it has been destroyed.
		//! well behaved objects will call this before shuffling off this mortal coil
		void unset_notify();

		virtual ~base_field();
	protected:
		base_field( const char* name,
			    const char* table );
		base_field();
		base_field( const base_field &ptr );
		void set_is_set( bool val );
	private:
		base_field & operator=(const base_field& ptr);
		const char* name_;
		const char* table_name_;
		std::string select_as_;
		virtual void unset_notifying_field()=0;
		virtual void set_string_value( const std::string& value ) = 0;
		virtual std::string string_curval() const = 0;

		std::string orig_value_;
		bool is_set_;
		omni_mutex is_set_mutex_;
		omni_mutex value_mutex_;
	};
}

std::ostream & operator << ( std::ostream& out_stream, SQL::base_field& f );

#endif // _SQL_BASE_FIELD_H_
