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


#ifndef _SQL_MANAGED_ROW_H_
#define _SQL_MANAGED_ROW_H_

#include "bc-server/sql/sql_ptr.h"
#include "bc-server/sql/base_field.h"
#include "bc-server/sql/table.h"
#include "omnithread.h"

namespace SQL {
	//! a class to handle selecting, and then either inserting or updateing a record
	//! if a where clause is specified, record will be updated,
	//! otherwise an insert will be performed
	class managed_row {
	public:
		//! ctor, set which table we are working with
		managed_row( const SQL::table& table );
		//! add a field
		bool add_field( SQL::base_field &field );
		//! get values, ie. perform select and insert values retrieved into fields
		//! set by add_field
		bool get_values( SQL::base_field &where );
		//! set sequence that should be checked if an insert
		//! is performed by write_values
		void set_sequence( SQL::base_field &sequence );
		//! write values to rdms
		bool write_values();
		~managed_row();
	private:
		// disallow copy
		SQL::managed_row::managed_row(const SQL::managed_row&);
		struct iterator {
			iterator();
			void operator=(const std::string& val);
			bool operator++(int);
			SQL::base_field& operator*() const;
			SQL::base_field *field;
			iterator *next;
		};

		void delete_iterator( iterator *it );
		omni_mutex iterator_mutex_;

		iterator *first_field_;
		SQL::table table_;
		SQL::base_field *where_;
		SQL::base_field *sequence_;
	};
}


#endif // _SQL_MANAGED_ROW_H_
