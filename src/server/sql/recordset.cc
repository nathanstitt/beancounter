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


#include "bc-server/sql/recordset.h"
#include "bc-server/sql/sql_ptr.h"
#include "bc-server/sql/commas.h"
using namespace SQL;

recordset::recordset( const SQL::table& table, 
		      SQL::row_container &row,
		      const SQL::base_field *where )
{
	SQL::sql_ptr sql;
	SQL::commas comma;
	(*sql) << "select ";
	for ( SQL::row_container::const_iterator it = row.begin();
	      it != row.end();
	      it++ ) {
		(*sql) << comma << (*it)->select_as();
	}
	std::list<SQL::row_container*>::value_type ba;
	//	ba = 2342;
	(*sql) << " from " << table.table_name();

	if ( where )
		(*sql) << " where " << where->name() << " = " << SQL::sql::quote( where->string_get() );

	sql->select<std::list<SQL::row_container*>, SQL::row_container > ( container_, row );
}




recordset::const_iterator
recordset::begin() const {
	return container_.begin();
}
recordset::const_iterator
recordset::end() const {
	return container_.end();
}


recordset::iterator
recordset::begin() {
	return container_.begin();
}
recordset::iterator
recordset::end() {
	return container_.end();
}
	


recordset::~recordset(){
	for ( iterator it = this->begin(); it != this->end(); it++ ){
		delete ( (*it) );
	}
}
