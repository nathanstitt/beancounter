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

        class entry_i : 
                public virtual POA_MODULES::entry,
                public TYPES::savable_i
        {
        public:
                entry_i( int id,const std::string& label="Module Entry" );
                entry_i( const std::string& label="Module Entry" );
                entry_i( const SQL::TABLES::modules::id<> &field, const std::string& label="Module Entry" );


		int id();

		CORBA::Boolean is_active();
		bool set_active( bool value );

		virtual CORBA::Boolean sync();

                virtual MODULES::mcode code();
                virtual TYPES::string_obj_ptr name();
                virtual TYPES::string_obj_ptr description();

		int operator = (int val);

		virtual ~entry_i();

        private:
                int id_;
		bool is_active_;
		SQL::managed_row mr;

		SQL::TABLES::modules::modules_seq<> sequence_;
		SQL::TABLES::modules::id<> where_;

		SQL::TABLES::modules::code<> code_;
		SQL::TABLES::modules::name<TYPES::string_obj_i> name_;
		SQL::TABLES::modules::description<TYPES::string_obj_i> description_;



	};


}



#endif // _MODULES_ENTRY_H_
