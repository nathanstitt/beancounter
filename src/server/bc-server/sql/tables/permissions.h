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

#ifndef _SQL_TABLES_PERMISSIONS_H_
#define _SQL_TABLES_PERMISSIONS_H_

#include "bc-server/sql/sql.h"
#include "bc-server/sql/table.h"
#include "bc-server/sql/field.h"
#include "bc-server/utils/conversion_functors.h"

namespace SQL {
        namespace TABLES {
                //! table permissions
                struct permissions : public table {
		    permissions() : table("permissions") { }

                        //! field id
                        template< typename T = null_observer<utils::int_t> >
                        struct id : public field<utils::int_t,T> {
                                //! ctor
                                id() : field<utils::int_t, T >( "id","permissions" ) {
                                }
                                //! copy ctor
                                id( const id& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual id<T>* clone() const { return new id<T>( *this );  }
                                //! create new instance
                                virtual id<T>* create() const { return new id<T>(); }

                        };


                        //! field permissions_seq
                        template< typename T = null_observer<utils::int_t> >
                        struct permissions_seq : public field<utils::int_t,T> {
                                //! ctor
                                permissions_seq() : field<utils::int_t, T >( "permissions_seq","permissions" ) {
                                }
                                //! copy ctor
                                permissions_seq( const permissions_seq& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual permissions_seq<T>* clone() const { return new permissions_seq<T>( *this );  }
                                //! create new instance
                                virtual permissions_seq<T>* create() const { return new permissions_seq<T>(); }

                        };


                        //! field parent
                        template< typename T = null_observer<utils::int_t> >
                        struct parent : public field<utils::int_t,T> {
                                //! ctor
                                parent() : field<utils::int_t, T >( "parent","permissions" ) {
                                }
                                //! copy ctor
                                parent( const parent& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual parent<T>* clone() const { return new parent<T>( *this );  }
                                //! create new instance
                                virtual parent<T>* create() const { return new parent<T>(); }

                        };


                        //! field code
                        template< typename T = null_observer<utils::int_t> >
                        struct code : public field<utils::int_t,T> {
                                //! ctor
                                code() : field<utils::int_t, T >( "code","permissions" ) {
                                }
                                //! copy ctor
                                code( const code& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual code<T>* clone() const { return new code<T>( *this );  }
                                //! create new instance
                                virtual code<T>* create() const { return new code<T>(); }

                        };


                        //! field module
                        template< typename T = null_observer<utils::int_t> >
                        struct module : public field<utils::int_t,T> {
                                //! ctor
                                module() : field<utils::int_t, T >( "module","permissions" ) {
                                }
                                //! copy ctor
                                module( const module& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual module<T>* clone() const { return new module<T>( *this );  }
                                //! create new instance
                                virtual module<T>* create() const { return new module<T>(); }

                        };


                        //! field name
                        template< typename T = null_observer<utils::str_t> >
                        struct name : public field<utils::str_t,T> {
                                //! ctor
                                name() : field<utils::str_t, T >( "name","permissions" ) {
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
                                description() : field<utils::str_t, T >( "description","permissions" ) {
                                }
                                //! copy ctor
                                description( const description& ptr) : field<utils::str_t,T >( ptr )  { }
                                //! clone field instance
                                virtual description<T>* clone() const { return new description<T>( *this );  }
                                //! create new instance
                                virtual description<T>* create() const { return new description<T>(); }

                        };

                };

        } // namspace TABLES 

} // namespace SQL 

#endif //  _SQL_TABLES_PERMISSIONS_H_
