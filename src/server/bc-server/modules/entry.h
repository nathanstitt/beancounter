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


#ifndef _MODULES_ENTRY_H_
#define _MODULES_ENTRY_H_
#include "bc-server/utils/tuples.h"
#include "bc-server/types/savable.h"
#include "bc-server/types/string_obj.h"
#include "bc-server/sql/tables/modules.h"
#include "bc-server/sql/table.h"
#include "bc-server/sql/recordset.h"
#include <vector>

namespace modules {
	//! holds all information about a module ( shared object, generally )
        class entry_i :
                public virtual POA_modules::entry,
                public types::savable_i
        {
        public:
		//! ctor, initialize from database id id
		 entry_i( int id );

		 //! ctor, will create new row unless set later with operator=
		 entry_i();
		//! unique id
		CORBA::Long id();
		//! return if module is active or not
		CORBA::Boolean is_active();
		//! set module active status to value
		bool set_active( bool value );
		//! module code as string
		std::string module_code();
		//! save changes made to database
		virtual CORBA::Boolean sync();
		//! code module goes by
                virtual modules::mcode code();
		//! name of module
                virtual types::string_obj_ptr name();
		//! description of module
                virtual types::string_obj_ptr description();
		//! set module to correspond to database id given by val
		int operator = (int id);
		//! return current value of database id
		int curval();
		//! dtor
		virtual ~entry_i();
        private:
		typedef utils::tuple<
			sql::tables::modules::code<>,
			sql::tables::modules::name<types::string_obj_i>,
			sql::tables::modules::description<types::string_obj_i> 
		> tuple_type;
		int id_;
		sql::recordset<tuple_type> rs;
		sql::row<tuple_type> *row;

                
		bool is_active_;

		// utility method to initialize state
		inline void read_values();
		// utility method to call whenever id is set
		inline void set_id( int new_value );

		sql::tables::modules::id<> where_;
		sql::tables::modules::modules_seq<> sequence_;

		sql::tables::modules::code<> *code_;
		sql::tables::modules::name<types::string_obj_i> *name_;
		sql::tables::modules::description<types::string_obj_i> *description_;
	};
}



#endif // _MODULES_ENTRY_H_
