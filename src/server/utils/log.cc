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

#include "bc-server/utils/log.h"
#include "bc-server/utils/hash_map.h"

#include <sys/types.h>
#include <unistd.h>
#include <iostream>
#include <iomanip>

typedef gnu::hash_map<const char*,log_level,gnu::hash<const char*> > log_cats_t;

static log_cats_t log_cats_;
static omni_mutex hash_mutex_;

static utils::logger* logstrm_ = 0;
static utils::null_logger* null_logstrm_ = 0;

static log_level default_level_=LOG_NOTICE;

static omni_mutex log_mutex_;

inline
log_level
cat_level( const char* category ){
	log_level ret_val = default_level_;
	log_cats_t::iterator it = log_cats_.find( category );
        if ( log_cats_.end() != it ){
                ret_val = (*it).second;
        }
	return ret_val;
}

utils::log_ptr
LOG( log_level ll, const char *category ) {
	if ( ll <= cat_level( category ) ){
		(*logstrm_) << std::setw(6)  <<  getpid() << " " << std::setw(10) << std::left << category << " : ";
		return utils::log_ptr( logstrm_ );
	} else {
		return utils::log_ptr( null_logstrm_ );
	}
}


bool
utils::set_log_level( log_level ll, const char* category ){
	hash_mutex_.lock();
	log_cats_[category] = ll;
	hash_mutex_.unlock();

	return true;
}

bool
utils::log_control::callback::shutdown() {
	delete logstrm_;
	logstrm_=0;
	delete null_logstrm_;
	null_logstrm_=0;
	return true;
};

utils::log_control::callback*
utils::log_control::callback::clone() const {
	return new callback;
}

std::string
utils::log_control::callback::name() const {
	return "logging";
}

bool
utils::log_control::initialize_logging( std::ostream& out,log_level default_level ){
	logstrm_ = new logger(out);
	null_logstrm_ = new null_logger;
	default_level_ = default_level;
	callback cb;
	::utils::register_callback( cb );
	return true;
}


utils::log_buffer::log_buffer(  std::ostream &dest_stream ) :
	dest_stream_( dest_stream )
{ 

}

int
utils::log_buffer::overflow(int c) {
	dest_stream_ << (char)c;
	return c;
}



utils::null_buffer::null_buffer(){ 

}


int
utils::null_buffer::overflow(int c) {
	return c;
}


utils::null_logger::null_logger() :
	// seems silly/dangerous to to do this, as output_buffer 
	// isn't defined yet, but is needed to keep gcc 3.x happy
	std::ostream( &null_buffer_ )
{
	
}



utils::logger::logger( std::ostream &dest_stream ) :
	// seems silly/dangerous to to do this, as output_buffer 
	// isn't defined yet, but is needed to keep gcc 3.x happy
	std::ostream( &output_buffer_ ),
	output_buffer_(  dest_stream )
{

}


utils::log_ptr::log_ptr( null_logger* logger ) :
	stream ( *logger ),
	count_( new unsigned int(1) ),
	count_mutex_( new omni_mutex )
{
	
}

utils::log_ptr::log_ptr( logger* logger ) :
	stream ( *logger ),
	count_( new unsigned int(1) ),
	count_mutex_( new omni_mutex )
{
	//	log_mutex_.lock();
}


std::ostream&
utils::log_ptr::operator*() const {
	return stream;
}


utils::log_ptr::log_ptr( const log_ptr& ptr ) :
	stream( ptr.stream ),
	count_( ptr.count_ ),
	count_mutex_( ptr.count_mutex_ )
{
	count_mutex_->lock();
	(*count_) += 1;
	count_mutex_->unlock();
}

utils::log_ptr::~log_ptr(){
	count_mutex_->lock();
	if (count_ && --(*count_)==0) {
		count_mutex_->unlock();
		delete count_;
		delete count_mutex_;
		log_mutex_.unlock();
	} else {
		count_mutex_->unlock();
	}
}
	

