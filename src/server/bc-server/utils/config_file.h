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


#ifndef _UTILS_CONFIG_FILE_H_
#define _UTILS_CONFIG_FILE_H_

#include "bc-server/utils/xml/tree_parser.h"
#include "bc-server/utils/signals.h"

namespace utils {
	class config_ptr;

	class config_file :
		public utils::xml::tree_parser
	{
		friend class ::utils::initialize_objects;
		friend class ::utils::config_ptr;
	private: // we may only be accessed by our friends
		static config_file* instance();

		struct callback : ::utils::callback {
			bool shutdown();
			callback* clone() const;
			std::string name() const;
		};
		//! init the cache
		static bool initialize();
		config_file();
		virtual ~config_file();
		config_file( const config_file& );
	};
};


#endif // _UTILS_CONFIG_FILE_H_
