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



SQL::field::field(const char* name, const char* table ) :
	name_(name),
	table_(table),
	modified_( false )
{

}

SQL::field::field() :
	name_(""),
	table_(""),
	modified_( false )
{

}

const char*
SQL::field::name(){
	return name_;
}

const char*
SQL::field::table(){
	return table_;
}

void
SQL::field::string_set(const std::string& value ){
	modified_ = true;
	this->set_string_value(value);
}

std::string
SQL::field::string_get(){
	return this->string_curval();
}

bool
SQL::field::is_modified(){
	return modified_;
}

void
SQL::field::set_not_modified(){
	modified_ = false;
}

std::string
SQL::field::operator=(const std::string& value){
	modified_ = true;
	this->set_string_value(value);
	return value;
}


void
SQL::field::set_modified(bool val){
	modified_ = val;
}

void
SQL::field::unset_notify(){
	this->unset_notifing_field();
}

SQL::field::~field(){
	this->unset_notify();
}

std::ostream &
operator << ( std::ostream& out_stream, SQL::field& field ){
        out_stream << field.string_get();
        return out_stream;
}
