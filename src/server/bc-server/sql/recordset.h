/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/* 
 * sql.h - Thu Aug 30 15:08:03 2001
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


#ifndef _SQL_RECORDSET_H_
#define _SQL_RECORDSET_H_

#include "bc-server/sql/field.h"
#include "bc-server/sql/table.h"
#include "bc-server/sql/row_container.h"

#include <list>

namespace SQL {
	//! simple container class that is smart enough to call clone rather than 
	//! copying the class for holding fields
	class recordset {
	public:
		//! iterator
		typedef std::list<row_container*>::iterator iterator;
		//! const iterator
		typedef std::list<row_container*>::const_iterator const_iterator;
		/** 
		 * @param table table name
		 * @param row example row to use for query
		 * @param where where clause
		 */
		recordset( const SQL::table& table, 
			   SQL::row_container &row, 
			   const SQL::base_field *where = 0 );
		//! const begin of results
		const_iterator begin() const;
		//! const end of results
		const_iterator  end() const;
		//! begin of results
		iterator begin();
		//! end of results
		iterator end();
		//! dtor
		~recordset();
	private:
		SQL::recordset::recordset(const SQL::recordset&);
		std::list<SQL::row_container*> container_;
	};

}

#endif // _SQL_RECORDSET_H_
