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
#include "bc-server/sql/row_container.h"
#include "bc-server/sql/tables/modules.h"
#include "bc-server/sql/recordset.h"

using namespace MODULES;

static cache* pinstance = 0;

cache*
cache::instance(){
	if (pinstance == 0){  // is it the first call?
                pinstance = new cache; // create sole instance
        }
        return pinstance;
}


bool
cache::activate_module( const std::string& code ){
	bool ret_val = false;
	entry_i *entry = this->get_entry( code );
	if ( entry ){
		ret_val = entry->set_active( true );
	}
	return ret_val;
}


bool
cache::activate_module( int id ){
	bool ret_val = false;
	entry_i *entry = this->get_entry( id );
	if ( entry ){
		ret_val = entry->set_active( true );
	}
	return ret_val;
}

entry_i*
cache::get_entry( const std::string& code ){
        entry_i *ret_val = 0;
        s_cache_mutex.lock();
	s_cache_t::iterator it = s_cache_.find( code );
        if ( s_cache_.end() != it ){
                ret_val = (*it).second;
        }
        s_cache_mutex.unlock();
        return ret_val;
}


entry_i*
cache::get_entry( int id ){
        entry_i *ret_val = 0;
        i_cache_mutex.lock();
	i_cache_t::iterator it = i_cache_.find( id );
        if ( i_cache_.end() != it ){
                ret_val = (*it).second;
        }
        i_cache_mutex.unlock();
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
	SQL::row_container rc;
	SQL::TABLES::modules::id<> id_field;
	rc.add_field( id_field );
	SQL::TABLES::modules module;

	SQL::recordset rs( module , rc );

	for ( SQL::recordset::iterator it = rs.begin(); rs.end() != it; it++ ){

		SQL::TABLES::modules::id<> *id = (*it)->get_field<SQL::TABLES::modules::id<> >(0);
		if ( id ) {
			MODULES::entry_i *entry = new MODULES::entry_i( id->get() );
			i_cache_.insert( std::pair<int,entry_i*>( id->get() , entry ) );
			s_cache_.insert( std::pair<std::string,entry_i*>( entry->code() , entry ) );
		}
	}
}


cache::~cache(){
	for ( i_cache_t::iterator it = i_cache_.begin() ;  i_cache_.end() != it; it++ ){
		delete ( (*it).second );
	}
}
