/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/* 
 * sql_ptr.cc - Thu Aug 31 12:02:34 2001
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

#include "bc-server/sql/sql_ptr.h"
#include <omnithread.h>

using namespace SQL;

static omni_mutex count_mutex;

sql_ptr::sql_ptr() :
	handle_( SQL::sql::handle() ),
	count_( new unsigned int(1) )
{
	assert ( handle_ );
}

sql_ptr::sql_ptr(sql_ptr const &ptr) :
	handle_( ptr.handle_ ),
	count_( ptr.count_ )
{
	count_mutex.lock();
	(*count_) += 1;
	count_mutex.unlock();
}


sql&
sql_ptr::operator*() const
{
	assert( handle_ );
	return *handle_;
}

sql*
sql_ptr::operator->() const
{
	assert( handle_ );
	return handle_;
}




sql_ptr &
sql_ptr::operator=( const sql_ptr& ptr)
{
	count_mutex.unlock();
	if (this != &ptr) {
		if (count_ && --(*count_)==0) {
			delete count_;
			handle_->release();
		}
		handle_ = ptr.handle_;
		count_ = ptr.count_;
		(*count_) += 1;
	}
	count_mutex.unlock();
	return *this;
}


sql*
sql_ptr::get() const
{
	assert( handle_ );
	return handle_;
}

void
sql_ptr::release(){
	handle_->release();
	handle_=0;
}

sql_ptr::~sql_ptr()
{
	count_mutex.lock();
	if (count_ && --(*count_)==0) {
		delete count_;
		if ( handle_ ) {
			handle_->release();
		}
	}
	count_mutex.unlock();
}
