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

#ifndef _SQL_TABLES_MODULES_H_
#define _SQL_TABLES_MODULES_H_

#include "bc-server/sql/sql.h"
#include "bc-server/sql/table.h"
#include "bc-server/sql/field.h"
#include "bc-server/utils/conversion_functors.h"

namespace sql {
        namespace tables {
                //! table modules
                struct modules : public table {
		    modules() : table("modules") { }

                        //! field id
                        template< typename T = null_observer<utils::int_t> >
                        struct id : public field<utils::int_t,T> {
                                //! ctor
                                id() : field<utils::int_t, T >( "id","modules" ) {
                                }
                                //! copy ctor
                                id( const id& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual id<T>* clone() const { return new id<T>( *this );  }
                                //! create new instance
                                virtual id<T>* create() const { return new id<T>(); }

                        };


                        //! field modules_seq
                        template< typename T = null_observer<utils::int_t> >
                        struct modules_seq : public field<utils::int_t,T> {
                                //! ctor
                                modules_seq() : field<utils::int_t, T >( "modules_seq","modules" ) {
                                }
                                //! copy ctor
                                modules_seq( const modules_seq& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual modules_seq<T>* clone() const { return new modules_seq<T>( *this );  }
                                //! create new instance
                                virtual modules_seq<T>* create() const { return new modules_seq<T>(); }

                        };


                        //! field code
                        template< typename T = null_observer<utils::str_t> >
                        struct code : public field<utils::str_t,T> {
                                //! ctor
                                code() : field<utils::str_t, T >( "code","modules" ) {
                                }
                                //! copy ctor
                                code( const code& ptr) : field<utils::str_t,T >( ptr )  { }
                                //! clone field instance
                                virtual code<T>* clone() const { return new code<T>( *this );  }
                                //! create new instance
                                virtual code<T>* create() const { return new code<T>(); }

                        };


                        //! field name
                        template< typename T = null_observer<utils::str_t> >
                        struct name : public field<utils::str_t,T> {
                                //! ctor
                                name() : field<utils::str_t, T >( "name","modules" ) {
                                }
                                //! copy ctor
                                name( const name& ptr) : field<utils::str_t,T >( ptr )  { }
                                //! clone field instance
                                virtual name<T>* clone() const { return new name<T>( *this );  }
                                //! create new instance
                                virtual name<T>* create() const { return new name<T>(); }

                        };


                        //! field description
                        template< typename T = null_observer<utils::str_t> >
                        struct description : public field<utils::str_t,T> {
                                //! ctor
                                description() : field<utils::str_t, T >( "description","modules" ) {
                                }
                                //! copy ctor
                                description( const description& ptr) : field<utils::str_t,T >( ptr )  { }
                                //! clone field instance
                                virtual description<T>* clone() const { return new description<T>( *this );  }
                                //! create new instance
                                virtual description<T>* create() const { return new description<T>(); }

                        };

                };

        } // namspace tables 

} // namespace sql 

#endif //  _SQL_TABLES_MODULES_H_
