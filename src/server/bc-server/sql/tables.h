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

#ifndef _SQL_TABLES_H_
#define _SQL_TABLES_H_

#include "bc-server/sql/table.h"
#include "bc-server/sql/field.h"
#include "bc-server/sql/notifying_field.h"
#include "bc-server/sql/valued_field.h"
#include "bc-server/utils/conversion_functors.h"

namespace SQL {
        namespace TABLES {

                //   table modules
                struct modules : public table {

                        modules() : table("modules"){ }

			struct modules_seq_v : public valued_field<UTILS::int_t> {
				modules_seq_v() : valued_field<UTILS::int_t>( "modules_seq","modules" ) { }
			};


			template<class T>
			struct id_n : public notifying_field<T,UTILS::int_t> {
				id_n( T *notify = 0 ) : notifying_field<T,UTILS::int_t>( "id","modules",notify ) { }
			};
			struct id_v : public valued_field<UTILS::int_t> {
				id_v() : valued_field<UTILS::int_t>( "id","modules" ) { }
			};


			template<class T>
			struct code_n : public notifying_field<T,UTILS::str_t> {
				code_n( T *notify = 0 ) : notifying_field<T,UTILS::str_t>( "code","modules",notify ) { }
			};
			struct code_v : public valued_field<UTILS::str_t> {
				code_v() : valued_field<UTILS::str_t>( "code","modules" ) { }
			};


			template<class T>
			struct name_n : public notifying_field<T,UTILS::str_t> {
				name_n( T *notify = 0 ) : notifying_field<T,UTILS::str_t>( "name","modules",notify ) { }
			};
			struct name_v : public valued_field<UTILS::str_t> {
				name_v() : valued_field<UTILS::str_t>( "name","modules" ) { }
			};


			template<class T>
			struct description_n : public notifying_field<T,UTILS::str_t> {
				description_n( T *notify = 0 ) : notifying_field<T,UTILS::str_t>( "description","modules",notify ) { }
			};
			struct description_v : public valued_field<UTILS::str_t> {
				description_v() : valued_field<UTILS::str_t>( "description","modules" ) { }
			};
                };

	}

}



#endif // _SQL_TABLES_H_
