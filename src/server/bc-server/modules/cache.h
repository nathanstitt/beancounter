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
#include <string>
#include <omnithread.h>

namespace MODULES {
	class cache {
	public:
		static cache* instance();
		bool activate_module( const std::string& code );
		bool activate_module( int id );

		entry_i* get_entry( const std::string& code );
		entry_i* get_entry( int id );
		static void shutdown();
	private:
		cache();
		~cache();
		entry_i* find_module(  const std::string& code );
		entry_i* find_module(  int id );

		omni_mutex i_cache_mutex;
		omni_mutex s_cache_mutex;

		typedef gnu::hash_map<int, entry_i*, gnu::hash<int> > i_cache_t;
		i_cache_t i_cache_;

		typedef gnu::hash_map<std::string, entry_i*, UTILS::str_hash > s_cache_t;		s_cache_t s_cache_;
	};
}

#endif // _MODULES_CACHE_H_
