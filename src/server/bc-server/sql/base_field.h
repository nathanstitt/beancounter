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

		virtual base_field* clone() const = 0;
		virtual base_field* create() const = 0;

		void lock();
		void unlock();

		std::string name() const;
		std::string table_name() const;

		void string_set(const std::string& value );
		std::string string_get() const;
		bool is_set() const;
		bool is_modified() const;
		std::string final();

		std::string operator=(const std::string& value);

		void unset_notify();

		~base_field();
	protected:
		base_field( const std::string& name,
		       const std::string& table );
		base_field();
		base_field( const base_field &ptr );
	private:
		base_field & operator=(const base_field& ptr);
		std::string name_;
		std::string table_name_;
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
