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



#include "bc-server/modules/cache.h"
#include "bc-server/utils/tuples.h"
#include "bc-server/sql/tables/modules.h"
#include "bc-server/sql/recordset.h"
#include <omnithread.h>
using namespace modules;

static cache* pinstance = 0;
static omni_mutex instance_mutex;

cache*
cache::instance(){
	if (pinstance == 0){  // is it the first call?
                pinstance = new cache; // create sole instance
        }
        return pinstance;
}



entry_i*
cache::get_entry( const std::string& code ){
        entry_i *ret_val = 0;
	entries_cache_t::iterator it = entries_cache_.find( code );
        if ( entries_cache_.end() != it ){
                ret_val = (*it).second;
        }
        return ret_val;
}

void
cache::shutdown(){
	if ( pinstance ){
		delete pinstance;
		pinstance = 0;
	}
}

cache::cache(){
	SQL::TABLES::modules table;
	SQL::recordset< utils::tuple< SQL::TABLES::modules::id<> > > rs( table );
	rs.exec();
	for ( SQL::recordset< utils::tuple< SQL::TABLES::modules::id<> > >::iterator row = rs.begin(); rs.end() != row; row++ ){
		modules::entry_i *entry = new modules::entry_i(  (*row)->field<0>()->get() );
		entry->_add_ref();
		entries_cache_.insert( std::pair<std::string,entry_i*>( entry->code() , entry ) );
	}
}


cache::~cache(){
	for ( entries_cache_t::iterator it = entries_cache_.begin() ;  entries_cache_.end() != it; it++ ){
		(*it).second->_remove_ref();
	}
}
