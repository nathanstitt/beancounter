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

#ifndef _SQL_TABLES_GROUPS_H_
#define _SQL_TABLES_GROUPS_H_

#include "bc-server/sql/sql.h"
#include "bc-server/sql/table.h"
#include "bc-server/sql/field.h"
#include "bc-server/utils/conversion_functors.h"

namespace SQL {
        namespace TABLES {
                //! table groups
                struct groups : public table {
		    groups() : table("groups") { }

                        //! field id
                        template< typename T = null_observer<UTILS::int_t> >
                        struct id : public field<UTILS::int_t,T> {
                                //! ctor
                                id() : field<UTILS::int_t, T >( "id","groups" ) {
                                }
                                //! copy ctor
                                id( const id& ptr) : field<UTILS::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual id<T>* clone() const { return new id<T>( *this );  }
                                //! create new instance
                                virtual id<T>* create() const { return new id<T>(); }

                        };


                        //! field groups_seq
                        template< typename T = null_observer<UTILS::int_t> >
                        struct groups_seq : public field<UTILS::int_t,T> {
                                //! ctor
                                groups_seq() : field<UTILS::int_t, T >( "groups_seq","groups" ) {
                                }
                                //! copy ctor
                                groups_seq( const groups_seq& ptr) : field<UTILS::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual groups_seq<T>* clone() const { return new groups_seq<T>( *this );  }
                                //! create new instance
                                virtual groups_seq<T>* create() const { return new groups_seq<T>(); }

                        };


                        //! field name
                        template< typename T = null_observer<UTILS::str_t> >
                        struct name : public field<UTILS::str_t,T> {
                                //! ctor
                                name() : field<UTILS::str_t, T >( "name","groups" ) {
                                }
                                //! copy ctor
                                name( const name& ptr) : field<UTILS::str_t,T >( ptr )  { }
                                //! clone field instance
                                virtual name<T>* clone() const { return new name<T>( *this );  }
                                //! create new instance
                                virtual name<T>* create() const { return new name<T>(); }

                        };


                        //! field description
                        template< typename T = null_observer<UTILS::str_t> >
                        struct description : public field<UTILS::str_t,T> {
                                //! ctor
                                description() : field<UTILS::str_t, T >( "description","groups" ) {
                                }
                                //! copy ctor
                                description( const description& ptr) : field<UTILS::str_t,T >( ptr )  { }
                                //! clone field instance
                                virtual description<T>* clone() const { return new description<T>( *this );  }
                                //! create new instance
                                virtual description<T>* create() const { return new description<T>(); }

                        };

                };

        } // namspace TABLES 

} // namespace SQL 

#endif //  _SQL_TABLES_GROUPS_H_
