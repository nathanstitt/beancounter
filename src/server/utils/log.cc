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
#include "bc-server/utils/config_ptr.h"

#include <sys/types.h>
#include <unistd.h>
#include <iostream>
#include <iomanip>
#include <fstream>

typedef gnu::hash_map<const char*,log_level,gnu::hash<const char*> > log_cats_t;

static log_cats_t log_cats_;
static omni_mutex hash_mutex_;

static utils::logger* logstrm_ = 0;
static utils::null_logger* null_logstrm_ = 0;
static std::ofstream *log_file_ = 0;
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

bool
logging_is_enabled() {
	return ( logstrm_ && null_logstrm_ );
}

const char*
utils::decode_log_level( log_level ll ) {
	switch( ll ) {
	case LOG_FATAL : 
		return "FATAL    ";
	case LOG_CRIT :
		return "CRITICAL ";
	case LOG_ERR :
		return "ERROR    ";
	case LOG_WARN :
		return "WARN     ";
	case LOG_NOTICE :
		return "NOTICE   ";
	case LOG_INFO :
		return "INFO     ";
	case LOG_DEBUG:
		return "DEBUG    ";
	default:
		return "HUH?     ";
	}
}


log_level
utils::encode_log_level( const std::string& level ) {
	
	if ( level == "FATAL" )
		return LOG_FATAL;
	if ( level == "CRITICAL" )
		return LOG_CRIT;
	if ( level == "ERROR" )
		return LOG_ERR;
	if ( level == "WARN" )
		return LOG_WARN;
	if ( level == "NOTICE" )
		return LOG_NOTICE;
	if ( level == "INFO" )
		return LOG_INFO;
	if ( level == "DEBUG" )
		return LOG_DEBUG;
	return LOG_DEBUG;
	
}



utils::log_ptr
LOG( log_level ll, const char *category ) {
	if ( ll <= cat_level( category ) ){
		(*logstrm_) << utils::decode_log_level(ll) << std::setw(6)  <<  getpid() << " " << std::setw(10) << std::left << category << " : ";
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
 	if ( log_file_ ) {
		if ( log_file_->is_open() ) {
			log_file_->close();
		}
		delete log_file_;
		log_file_=0;
	}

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
utils::log_control::initialize(){
	callback cb;
	::utils::register_callback( cb );	
	null_logstrm_ = new null_logger;
	std::string level,file;

	utils::config_ptr config;
	utils::xml::node &root = config->get_root_node();

	utils::xml::node::const_iterator child(root.begin()), child_end(root.end());
	for (; child != child_end; ++child) {
		if ( ! strcmp (child->get_name(), "logging" ) ) {
			utils::xml::node::const_iterator ch( (*child).begin()), child_end((*child).end());
			for (; ch != child_end; ++ch) {
				if ( ! strcmp( ch->get_name(),"level" ) && ch->get_content() ){
					level = ch->get_content();
				} else if ( ! strcmp( ch->get_name(),"file" ) && ch->get_content() ){
					file = ch->get_content();
				}
			}
			break;
		}
	}

	config.release();

	if ( ! file.empty() ){
		log_file_ = new std::ofstream();
		log_file_->open( file.c_str() );
		if ( log_file_  && log_file_->is_open() ) {
			logstrm_ = new logger( *log_file_ );
		}
	} else {
		logstrm_ = new logger( std::cout );
		default_level_ =  encode_log_level( level );
	}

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
		//	log_mutex_.unlock();
	} else {
		count_mutex_->unlock();
	}
}
