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

#include "bc-server/sql/base_field.h"
#include "bc-server/utils/log.h"

SQL::base_field::base_field(const char* name,
			    const char* table ) :
	name_(name),
	table_name_(table),
	is_set_( false )
{

}

SQL::base_field::base_field() :
	name_(""),
	table_name_(""),
	is_set_( false )
{

}

SQL::base_field*
SQL::base_field::clone() const {
	return new base_field( *this );
}

SQL::base_field*
SQL::base_field::create() const {
	return new base_field( *this );
}


SQL::base_field::base_field( const SQL::base_field &ptr ) : 
	name_(ptr.name_),
	table_name_(ptr.table_name_),
	is_set_( ptr.is_set_ ),
	select_as_ ( ptr.select_as_)
{

}


const SQL::base_field&
SQL::base_field::operator=(const SQL::base_field& ptr){
	name_ = ptr.name_;
	table_name_ = ptr.table_name_;
	is_set_ = ptr.is_set_;
	select_as_ = ptr.select_as_;
	return ptr;
}

void
SQL::base_field::lock(){
	value_mutex_.lock();
}


void
SQL::base_field::unlock(){
	value_mutex_.unlock();
}



const char*
SQL::base_field::name() const{
	return name_;
}

const char*
SQL::base_field::table_name() const{
	return table_name_;
}

void
SQL::base_field::string_set(const std::string& value ){
	value_mutex_.lock();
	if ( ! is_set_ ) {
		orig_value_ = value;
		is_set_=true;
	}
	value_mutex_.unlock();
	this->set_string_value(value);
}

std::string
SQL::base_field::string_get() const {
	return this->string_curval();
}

bool
SQL::base_field::is_set() const {
	return is_set_;
}

void
SQL::base_field::set_is_set( bool val ){
	is_set_ = val;
}

bool
SQL::base_field::is_modified() const{
	return	( this->string_curval() != orig_value_ );
}


std::string
SQL::base_field::final(){
	is_set_ = false;
	orig_value_ = this->string_curval();
	return orig_value_;
}

std::string
SQL::base_field::operator=(const std::string& value){
	this->string_set(value);
	return value;
}


std::string
SQL::base_field::select_as(){
	if ( select_as_.empty() ) {
		return  name_;
	} else {
		return select_as_;
	}
}

bool
SQL::base_field::set_select_as( const std::string& value ){
	select_as_ = value;
	return true;
}

void
SQL::base_field::unset_observe() {
	this->unset_observeing_field();
}

SQL::base_field::~base_field(){

}

std::ostream &
operator << ( std::ostream& out_stream, SQL::base_field& f ){
        out_stream << f.string_get();
        return out_stream;
}

void
SQL::base_field::unset_observeing_field(){
	assert ( false );
}

void
SQL::base_field::set_string_value( const std::string& value ){
	assert ( false );
}

std::string
SQL::base_field::string_curval() const {
	assert ( false );
}
