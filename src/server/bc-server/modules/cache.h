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
#ifndef _MODULES_CACHE_H_
#define _MODULES_CACHE_H_

#include "bc-server/utils/misc_functors.h"
#include "bc-server/utils/hash_map.h"
#include "bc-server/modules/entry.h"
#include "bc-server/utils/signals.h"
#include <string>

namespace modules {

	//! class cache, holds instances off all modules registered with the system
	//! and whether they are activated ( dlopened ) or not.  Is a singleton.
	class cache {
		typedef gnu::hash_map<int, entry_i* > entries_cache_t;
		entries_cache_t entries_cache_;
		friend class ::utils::initialize_objects;
	public:
		//! return instance of the singleton
		static cache* instance();
		//! get entry coresponding to code, returns null pointer
		//! if entry does not exist
		entry_i* get_entry( const std::string& code );
		//! get entry coresponding to entry_id, returns null pointer
		//! if entry does not exist
		entry_i* get_entry( int entry_id );

		//! insert all entries into container
		template <class T>
		bool all_entries( T &container ) {
			for ( entries_cache_t::iterator it = entries_cache_.begin();
			      entries_cache_.end() != it; it++ ){
				*container++ =  (*it).second;
			}
			return true;
		}
	private:
		struct callback : ::utils::callback {
			bool shutdown();
			callback* clone() const;
			std::string name() const;
		};
		//! init the cache
		static bool initialize();
		cache();
		cache( const cache& );
		~cache();
		// find and return module represented by code,
		// returns NULL if not found
		entry_i* find_module(  const std::string& code );

		

	};
}

#endif // _MODULES_CACHE_H_
