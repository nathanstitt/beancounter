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


#include "bc-server/modules/entries.h"
#include "bc-server/modules/cache.h"
#include <list>
#include <iterator>

using namespace MODULES;

modules_seq*
entries_i::registered_modules(){
	modules_seq *ret_val = new modules_seq;
	
	cache *m_cache = cache::instance();
	
	std::list<entry_i*> entries;

	std::insert_iterator<std::list<entry_i*> > ii(entries, entries.begin());

	m_cache->all_entries< std::insert_iterator<std::list<entry_i*> > >( ii );
	int i = 0;
	for ( std::list<entry_i*>::iterator it =  entries.begin(); entries.end() != it; it++ ){
		ret_val->length( ret_val->length() + 1 );
		(*ret_val)[i] = (*it)->_this();
	}
	return ret_val; 
}

modules_seq*
entries_i::active_modules(){
	modules_seq *ret_val = new modules_seq;
	
	cache *m_cache = cache::instance();

	std::list<entry_i*> entries;

	std::insert_iterator<std::list<entry_i*> > ii(entries, entries.begin());

	m_cache->all_entries< std::insert_iterator<std::list<entry_i*> > >( ii );
	int i = 0;
	for ( std::list<entry_i*>::iterator it =  entries.begin(); entries.end() != it; it++ ){
		if ( (*it)->is_active() ) {
			ret_val->length( ret_val->length() + 1 );
			(*ret_val)[i] = (*it)->_this();
		}
	}
	return ret_val; 
}


CORBA::Boolean
entries_i::is_registered( const char *code ){
	cache *m_cache = cache::instance();
	if ( m_cache->get_entry( code ) ){
		return true;
	} else {
		return false;
	}
}


CORBA::Boolean
entries_i::is_active( const char *code ){
	bool ret_val = false;
	cache *m_cache = cache::instance();
	entry_i *entry = m_cache->get_entry( code );
	if ( entry ){
		ret_val = entry->is_active();
	}
	return ret_val;
}

entry_ptr
entries_i::get_module( const char *code ){
cache *m_cache = cache::instance();
	entry_i *entry = m_cache->get_entry( code );
	if ( entry ){
		return entry->_this();
	} else {
		return entry::_nil();
	}
}
