/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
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
#include "bc-server/utils/conversion_functors.h"

namespace SQL {
        namespace TABLES {
                struct modules : public table {
		    modules() : table("modules") { }

                        // id
                        template< typename T = null_notify<UTILS::int_t> >
                        struct id : public field<UTILS::int_t,T> {
                                id() : field<UTILS::int_t, T >( "id","modules" ) { }
                                id( const id& ptr) : field<UTILS::int_t,T >( ptr )  { }
                                virtual id<T>* clone() const { return new id<T>( *this );  }
                                virtual id<T>* create() const { return new id<T>("id","modules"); }

                        };


                        // modules_seq
                        template< typename T = null_notify<UTILS::int_t> >
                        struct modules_seq : public field<UTILS::int_t,T> {
                                modules_seq() : field<UTILS::int_t, T >( "modules_seq","modules" ) { }
                                modules_seq( const modules_seq& ptr) : field<UTILS::int_t,T >( ptr )  { }
                                virtual modules_seq<T>* clone() const { return new modules_seq<T>( *this );  }
                                virtual modules_seq<T>* create() const { return new modules_seq<T>("modules_seq","modules"); }

                        };


                        // code
                        template< typename T = null_notify<UTILS::str_t> >
                        struct code : public field<UTILS::str_t,T> {
                                code() : field<UTILS::str_t, T >( "code","modules" ) { }
                                code( const code& ptr) : field<UTILS::str_t,T >( ptr )  { }
                                virtual code<T>* clone() const { return new code<T>( *this );  }
                                virtual code<T>* create() const { return new code<T>("code","modules"); }

                        };


                        // name
                        template< typename T = null_notify<UTILS::str_t> >
                        struct name : public field<UTILS::str_t,T> {
                                name() : field<UTILS::str_t, T >( "name","modules" ) { }
                                name( const name& ptr) : field<UTILS::str_t,T >( ptr )  { }
                                virtual name<T>* clone() const { return new name<T>( *this );  }
                                virtual name<T>* create() const { return new name<T>("name","modules"); }

                        };


                        // description
                        template< typename T = null_notify<UTILS::str_t> >
                        struct description : public field<UTILS::str_t,T> {
                                description() : field<UTILS::str_t, T >( "description","modules" ) { }
                                description( const description& ptr) : field<UTILS::str_t,T >( ptr )  { }
                                virtual description<T>* clone() const { return new description<T>( *this );  }
                                virtual description<T>* create() const { return new description<T>("description","modules"); }

                        };

                };

        } // namspace TABLES 

} // namespace SQL 

#endif // _SQL_TABLES_H_
