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




#include "bc-server/sql/field.h"

#include <iostream>

SQL::field::field(const std::string& name,
		  const std::string& table ) :
	name_(name),
	table_(table),
	is_set_( false )
{

}

SQL::field::field() :
	name_(""),
	table_(""),
	is_set_( false )
{

}

SQL::field::field( const SQL::field &ptr ) : 
	name_(ptr.name_),
	table_(ptr.table_),
	is_set_( ptr.is_set_ )
{

};


void
SQL::field::lock(){
	value_mutex_.lock();
}


void
SQL::field::unlock(){
	value_mutex_.unlock();
}



std::string
SQL::field::name() const{
	return name_;
}

std::string
SQL::field::table() const{
	return table_;
}

void
SQL::field::string_set(const std::string& value ){
	value_mutex_.lock();
	if ( ! is_set_ ) {
		orig_value_ = value;
		is_set_=true;
	}
	value_mutex_.unlock();
	this->set_string_value(value);
}

std::string
SQL::field::string_get() const {
	return this->string_curval();
}

bool
SQL::field::is_set() const {
	return is_set_;
}


bool
SQL::field::is_modified() const{
	std::cout << this->string_curval() << " " <<  orig_value_ << "\n";
	return	( this->string_curval() != orig_value_ );
}


std::string
SQL::field::final(){
	is_set_ = false;
	orig_value_ = this->string_curval();
	return orig_value_;
}

std::string
SQL::field::operator=(const std::string& value){
	this->string_set(value);
	return value;
}



void
SQL::field::unset_notify(){
	this->unset_notifying_field();
}

SQL::field::~field(){

}

std::ostream &
operator << ( std::ostream& out_stream, SQL::field& f ){
        out_stream << f.string_get();
        return out_stream;
}
