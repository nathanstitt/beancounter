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


#include "bc-server/sql/managed_row.h"
#include "bc-server/sql/commas.h"

using namespace SQL;

managed_row::managed_row() :
	where_( 0 ),
	sequence_( 0 )
{

}
bool
managed_row::add_field( SQL::field &field ) {
	iterator *field_s = new iterator;
	iterator_mutex_.lock();
	field_s->field = &field;
	if ( first_field_ ){
		field_s->next=first_field_;
	}
	first_field_ = field_s;
	iterator_mutex_.unlock();
	return true;
}


bool
managed_row::get_values( SQL::field &where ){
	bool ret_val = false;
	where_=&where;
	SQL::commas comma;
	SQL::sql_ptr sql;
	(*sql) << "select ";
	for ( iterator *field = first_field_; field ; field=field->next ){
		(*sql) << comma << " " << field->field->name();
	}
	
	(*sql) << " from " << where_->table() << " where " << where_->name() << " = " << sql->quote( where_->string_get() );

	ret_val = sql->select_one< iterator >( *first_field_ );

	return ret_val;
}


bool
managed_row::write_values(){
	bool ret_val = false;
	SQL::sql_ptr sql;
	SQL::commas comma;
	if ( where_ ) {
		(*sql) << "update " << where_->table() << " set ";
		for ( iterator *field = first_field_; field ; field=field->next ){
			if ( (*(*field)).is_modified() ){
				(*sql) << comma << (*(*field)).name() << " = " << sql->quote( (*(*field)).string_get() ) << " ";
			}
		}
		(*sql) << "where " << where_->table() << " = " << sql->quote( where_->string_get() );
		sql->exec();
	} else {
		(*sql) << "insert into " << where_->table() << " (";
		for ( iterator *field = first_field_; field ; field=field->next ){
			(*sql) << comma << (*(*field)).name();
		}
		comma.reset();
		(*sql) << " ) values ( ";
		for ( iterator *field = first_field_; field ; field=field->next ){
			(*sql) << comma << sql->quote ( (*(*field)).string_get() );
		}

		(*sql) << ")";

		if (  sequence_ ) {
			(*sequence_) = sql->insert( sequence_->string_get() );
		} else {
			sql->exec();
		}
	}

	return ret_val;
}


void
managed_row::set_sequence( SQL::field &sequence ){
	sequence_ = &sequence;
}


managed_row::iterator::iterator() :
	next(0),
	field(0)
{

}

void
managed_row::iterator::operator=( const std::string &val ){
	if ( field ){
		(*field)=val;
	}
}

bool
managed_row::iterator::operator++(int){
	bool ret_val = false;
	if ( next ){
		ret_val = true;
		field = next->field;
		next = next->next;
	}
	return ret_val;
}
SQL::field&
managed_row::iterator::operator*() const{
	return *field;
}
