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
#include "bc-server/sql/field.h"
#include "omnithread.h"

namespace SQL {
	class managed_row {
	public:
		managed_row();
		bool add_field( SQL::field &field );
		bool get_values( SQL::field &where );
		bool write_values();
		void check_sequence( const SQL::field& sequence );
	private:

		struct iterator {
			iterator();
			void operator=(const std::string& val);
			bool operator++(int);
			SQL::field& operator*() const;
			SQL::field *field;
			iterator *next;
		};

		omni_mutex iterator_mutex_;

		iterator *first_field_;


		SQL::field *where_;
		SQL::field *sequence_;
	};
}


#endif // _SQL_MANAGED_ROW_H_
