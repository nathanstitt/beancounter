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

/**
 * @brief  holds various conversion functors, primarily for use in the SQL::field class
 */


#ifndef _UTILS_CONVERSION_FUNCTORS_H_
#define _UTILS_CONVERSION_FUNCTORS_H_

#include <sstream>
#include <stdlib.h>

namespace UTILS {

	//! string to integer functor
	struct strtoi {
		typedef int result_type;
		typedef std::string argument_type;
		result_type operator()(const argument_type& x) const { 
			return atoi( x.c_str() );
		}
	};

	//! integor to string functor
	struct itostr {
		typedef std::string result_type;
		typedef int argument_type;
		result_type operator()(argument_type x) const { 
			std::stringstream val;
			val << x;
			return val.str();
		}
	};

	//! combo strtoi and itostr functor
	struct int_t {
		typedef int value_type;
		strtoi from_string;
		itostr to_string;
	};


	//! string to bool, converts t, T, y, Y, or 1 to true
	struct strtobool {
		typedef bool result_type;
		typedef std::string argument_type;
		result_type operator()(const argument_type& x) const { 
			result_type ret_val = false;
			if ( "t" == x || "T" == x || "y" == x || "Y" == x || "1" == x ) {
				ret_val = true;
			}
			return ret_val;
		}
	};

	//! bool to string, converst true to t and false to f
	struct booltostr {
		typedef bool argument_type;
		typedef std::string result_type;
		result_type operator()(argument_type x) const { 
			std::string ret_val;
			if ( true == x ) {
				ret_val = "t";
			} else {
				ret_val = "f";
			}
			return ret_val;
		}
	};

	//! combo strtobool and booltostr functor
	struct bool_t {
		typedef bool value_type;
		strtobool from_string;
		booltostr to_string;
	};

	//! a rather useless functor that converts a string to string. WOW!
	//! needed for passing as a template arg to field class.
	struct str_t {
		typedef std::string value_type;
		value_type from_string(const std::string& str) const{
			return str;
		}
		value_type to_string(const std::string& str) const{
			return str;
		}
	};


}

#endif // _UTILS_CONVERSION_FUNCTORS_H_
