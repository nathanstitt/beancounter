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

#ifndef _UTILS_CONVERSION_FUNCTORS_H_
#define _UTILS_CONVERSION_FUNCTORS_H_

#include <sstream>
#include <stdlib.h>

namespace UTILS {
	struct strtoi : public std::unary_function< std::string,int> {
		result_type operator()(const argument_type& x) { 
			return atoi( x.c_str() );
		}
	};

	struct itostr : public std::unary_function<int,std::string> {
		result_type operator()(argument_type x) { 
			std::stringstream val;
			val << x;
			return val.str();
		}
	};

	struct strtostr : public std::unary_function<std::string,std::string> {
		result_type operator()(argument_type x) { 
			std::string ret_val;
			ret_val = x;
			return ret_val;
		}
	};

}

#endif // _UTILS_CONVERSION_FUNCTORS_H_
