/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/* 
 * config_ptr.cc - Thu Aug 31 12:02:34 2001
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

#include "bc-server/utils/config_ptr.h"
#include <omnithread.h>

using namespace utils;

static omni_mutex config_mutex;

config_ptr::config_ptr() :
	file_( config_file::instance() )
{
	config_mutex.lock();
}


config_file&
config_ptr::operator*() const
{
	assert( file_ );
	return *file_;
}

config_file*
config_ptr::operator->() const
{
	assert( file_ );
	return file_;
}


void
config_ptr::release(){
	config_mutex.unlock();
	file_=0;
}

config_ptr::~config_ptr()
{
	this->release();
}
