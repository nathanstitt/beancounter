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


#ifndef _MODULES_ENTRIES_H_
#define _MODULES_ENTRIES_H_

#include "bc-server/types/savable.h"
#include "bc-server/types/string_obj.h"
#include "bc-server/sql/tables/modules.h"
#include "bc-server/sql/table.h"
#include "bc-server/sql/managed_row.h"
#include <vector>

namespace MODULES {
	//! gatekeeper interface to get information about modules
	//! registered with the system
        class entries_i :
                public virtual POA_MODULES::entries,
		public PortableServer::RefCountServantBase  
	{
	public:
		//! get sequence of all modules in system
		virtual modules_seq* registered_modules();
		//! get sequence of all active modules in system
		virtual modules_seq* active_modules();
		//! is module registered in system
		virtual CORBA::Boolean is_registered( const char *code );
		//! is module active in system
		virtual CORBA::Boolean is_active( const char *code );
		//! return module matching code
		virtual entry_ptr get_module( const char *code );
	};
}

#endif //  _MODULES_ENTRIES_H_
