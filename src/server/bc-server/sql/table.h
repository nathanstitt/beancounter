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


#ifndef _SQL_TABLE_H_
#define _SQL_TABLE_H_

#include <iostream>
#include <string>

namespace sql {
	//! table class, basically a wrapper around std::string at present
	class table {
	public:
		//! ctor, sets name
		table( const std::string& name);
		//! return table name
		std::string table_name() const;
		//! ctor
		virtual ~table();
	protected:
		std::string name_;
	};
}

std::ostream & operator << ( std::ostream& out_stream, sql::table& tb );

#endif // _SQL_TABLE_H_
