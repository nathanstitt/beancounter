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

#include "bc-server/types/savable.h"
#include "bc-server/types/string_obj.h"
#include "bc-server/sql/tables/modules.h"
#include "bc-server/sql/table.h"
#include "bc-server/sql/managed_row.h"
#include <vector>

namespace MODULES {
	//! holds all information about a module ( shared object, generally )
        class entry_i :
                public virtual POA_MODULES::entry,
                public TYPES::savable_i
        {
        public:
		//! ctor, initialize from database id id
		/** 
		 * @param id database id value
		 */
		 entry_i( int id );

		 //! ctor, will create new row unless set later with operator=
		 entry_i();

		/** 
		* @return id column that object corresponds to
		*/
		int id();

		//! return if module is active or not
		CORBA::Boolean is_active();
		//! set module active status to value
		bool set_active( bool value );
		//! save changes made to database
		virtual CORBA::Boolean sync();
		//! code module goes by
                virtual MODULES::mcode code();
		//! name of module
                virtual TYPES::string_obj_ptr name();
		//! description of module
                virtual TYPES::string_obj_ptr description();
		//! set module to correspond to database id given by val
		int operator = (int val);

		virtual ~entry_i();

        private:
                int id_;
		bool is_active_;
		SQL::managed_row mr;

	
		SQL::TABLES::modules::id<> where_;
		SQL::TABLES::modules::modules_seq<> sequence_;

		SQL::TABLES::modules::code<> code_;
		SQL::TABLES::modules::name<TYPES::string_obj_i> name_;
		SQL::TABLES::modules::description<TYPES::string_obj_i> description_;
	};
}



#endif // _MODULES_ENTRY_H_
