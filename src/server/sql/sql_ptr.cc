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

using namespace SQL;


sql_ptr::sql_ptr() :
	handle_( SQL::sql::handle() ),
	count_( new unsigned int(1) ),
	count_mutex_( new omni_mutex )
{
	assert ( handle_ );
}

sql_ptr::sql_ptr(sql_ptr const &ptr) :
	handle_( ptr.handle_ ),
	count_( ptr.count_ ),
	count_mutex_( ptr.count_mutex_ )
{
	count_mutex_->lock();
	(*count_) += 1;
	count_mutex_->unlock();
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
	count_mutex_->lock();
	if (count_ && --(*count_)==0) {
		count_mutex_->unlock();
		delete count_;
		delete count_mutex_;
		if ( handle_ ) {
			handle_->release();
		}
	} else {
		count_mutex_->unlock();
	}

}
