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

#ifndef _UTILS_LOG_H_
#define _UTILS_LOG_H_

#include <iostream>
#include "omnithread.h"

//! log levels
/*! 
 *  Are:
 *    - LOG_EMERG Emergency 
 * The most serious level.  Should be used extremely rarely, 
 * the next action the code should perform is be exit(1);
 * At a later date this class may uppercase the stream.
 *    - LOG_ALERT Alert
 * Used for serious errors that may or may not warrant program exit.
 *    - LOG_ERR Erorr
 * An error occured that generally does not warrant exiting the program.
 *    - LOG_WARN Warning
 * Used for errors that need to be corrected, but can be worked around
 * without exiting.
 *    - LOG_INFO General info such as program start up, client connect, login etc.
 *    - LOG_DEBUG Everything you can think of.. class constructed and destroyed, 
 * user blew nose, etc.
 */
enum log_level {
        LOG_FATAL=1,
        LOG_EMERG,
        LOG_CRIT,
        LOG_ERR,
        LOG_WARN,
        LOG_NOTICE,
        LOG_INFO,
        LOG_DEBUG,
};

namespace UTILS {

	extern bool set_log_level( log_level ll, const char* category="nullum" );
	extern bool initialize_logging( std::ostream& out,log_level default_level );


	class log_buffer : public std::streambuf {
	public:
		log_buffer( std::ostream &dest_stream );
	protected:
		int overflow(int c);
	private:
		std::ostream &dest_stream_;
	};


	class null_buffer : public std::streambuf {
	public:
		null_buffer();
	protected:
		int overflow(int c);
	};


	class null_logger :  public std::ostream {
		null_buffer null_buffer_;
	public:
		null_logger();
	};


	class logger : public std::ostream {
		log_buffer output_buffer_;
	public:
		logger( std::ostream &dest_stream );
	};

	class log_ptr {
	public:
		std::ostream& operator*() const;
		std::ostream &stream;
		log_ptr( null_logger* logger );
		log_ptr( logger* logger );
		log_ptr( const log_ptr& ptr );
		~log_ptr();
	private:
		unsigned int *count_;
		omni_mutex *count_mutex_;
	
	};


}

extern UTILS::log_ptr LOG( log_level ll=LOG_NOTICE, const char *category="nullum" );

#endif // _UTILS_LOG_H_
