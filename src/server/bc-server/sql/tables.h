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
                class modules : public table {
                public:
                        modules() : table("modules"){ }

			class modules_seq : public valued_field<int, UTILS::itostr,UTILS::strtoi > {
			public:
				modules_seq() : valued_field<int, UTILS::itostr,UTILS::strtoi >
				( "modules_seq","modules" ) { }
				virtual ~modules_seq() { }
			};

			template <class T>
			class id : public notifying_field<T,int, UTILS::itostr,UTILS::strtoi > {
			public:
				id( T* notify = 0 ) : notifying_field<T,int, UTILS::itostr,UTILS::strtoi >
				( "id","modules",notify ) { }
				virtual ~id() { }
			};

			template <class T>
			class code : public notifying_field<T,std::string, UTILS::strtostr, UTILS::strtostr > {
			public:
				code( T* notify = 0 ) : 
					notifying_field<T, std::string,  UTILS::strtostr, UTILS::strtostr >
				( "code","modules",notify ) { }
				virtual ~code() { }
			};

			template <class T>
			class name : public notifying_field<T,std::string,  UTILS::strtostr, UTILS::strtostr > {
			public:
				name( T* notify = 0 ) : 
					notifying_field<T, std::string,  UTILS::strtostr, UTILS::strtostr >
				( "name","modules",notify ) { }
				virtual ~name() { }
			};

			template <class T>
			class description : public notifying_field<T,std::string, UTILS::strtostr, UTILS::strtostr > {
			public:
				description( T* notify = 0 ) : 
					notifying_field<T, std::string,  UTILS::strtostr, UTILS::strtostr >
				( "description","modules",notify ) { }
				virtual ~description() { }
			};


                };

	}

}



#endif // _SQL_TABLES_H_
