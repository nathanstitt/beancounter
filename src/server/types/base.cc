/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * base.cc - Sat Feb 23 18:45:03 2002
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


#include "bc-server/types/base.h"
#include <iostream>
using namespace TYPES;

base_i::base_i( const std::string& label ) :
	label_(label),
	field_( 0 ),
	number_in_use_( 0 )
{
	this->blank_attribs();
}


void
base_i::blank_attribs(){
	read_only_ = false;
	linked_=false;
	mandatory_=false;
	error_=ERRORS::NULLUM;
}

// readonly
bool
base_i::set_read_only(bool val){
	read_only_=val;
	return true;
}

CORBA::Boolean
base_i::is_read_only(){
	// return whatever we were set to
	return read_only_;
}

// linked
bool
base_i::set_linked(bool val){
	linked_=val;
	return true;
}

CORBA::Boolean
base_i::is_linked(){
	return linked_;
}



// mandatory
bool
base_i::set_mandatory(bool val){
	mandatory_=val;
	return true;
}

CORBA::Boolean
base_i::is_mandatory(){
	return mandatory_;
}



// error
bool
base_i::set_error(ERRORS::type val){
	error_=val;
	return true;
}

ERRORS::type
base_i::error(){
	return error_;
}

// label
bool
base_i::set_label(const std::string& label){
	label_=label;
	return true;
}

char*
base_i::label(){
	return  CORBA::string_dup( label_.c_str() );
}

void
base_i::set_field( SQL::base_field *field ){
	field_ = field;
}

void
base_i::unset_field(){
	field_ = 0;
}


base_i::~base_i(){
	if ( field_ ){
		field_->unset_notify();
	}
}


void
base_i::_add_ref(){
	in_use_mutex_.lock();
	number_in_use_++;
	std::cout << this << " add_ref for    " << label_ << " Count is: " << number_in_use_ << std::endl;
	in_use_mutex_.unlock();
}

void
base_i:: _remove_ref(){
	in_use_mutex_.lock();
	number_in_use_--;
	std::cout << this << " remove_ref for " << label_ << " Count is: " << number_in_use_ << std::endl;
	in_use_mutex_.unlock();

}
