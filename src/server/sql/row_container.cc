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

#include "bc-server/sql/row_container.h"

using namespace sql;

row_container::row_container(){

};
	
row_container::row_container( const row_container &rc )
{
	for ( const_iterator it = rc.begin(); it != rc.end(); it++ ) {
		fields_.push_back ( (*it)->clone() );
	}
}

bool
row_container::add_field( sql::base_field &field ){
	fields_.push_back( field.clone() );
}

base_field*
row_container::operator[](int index){
	base_field *ret_val = 0;
	if ( index <= fields_.size() ) {
		ret_val = fields_[ index ];
	}
	return ret_val;
}

row_container::iterator
row_container::begin()  {
	return fields_.begin();
}
row_container::iterator
row_container::end() {
	return fields_.end();
}

row_container::const_iterator
row_container::begin() const {
	return fields_.begin();
}

row_container::const_iterator
row_container::end() const{
	return fields_.end();
}

row_container&
row_container::operator=(const row_container& rc) {
	if (this != &rc){
		for ( const_iterator it = rc.begin(); it != rc.end(); it++ ) {
			fields_.push_back ( (*it)->clone() );
		}
	}
	return *this;
}

row_container::~row_container(){
	for ( const_iterator it = this->begin(); it != this->end(); it++ ) {
		delete (*it);
	}
}
