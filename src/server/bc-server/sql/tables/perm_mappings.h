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

#ifndef _SQL_TABLES_PERM_MAPPINGS_H_
#define _SQL_TABLES_PERM_MAPPINGS_H_

#include "bc-server/sql/sql.h"
#include "bc-server/sql/table.h"
#include "bc-server/sql/field.h"
#include "bc-server/utils/conversion_functors.h"

namespace SQL {
        namespace TABLES {
                //! table perm_mappings
                struct perm_mappings : public table {
		    perm_mappings() : table("perm_mappings") { }

                        //! field id
                        template< typename T = null_observer<utils::int_t> >
                        struct id : public field<utils::int_t,T> {
                                //! ctor
                                id() : field<utils::int_t, T >( "id","perm_mappings" ) {
                                }
                                //! copy ctor
                                id( const id& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual id<T>* clone() const { return new id<T>( *this );  }
                                //! create new instance
                                virtual id<T>* create() const { return new id<T>(); }

                        };


                        //! field perm_mappings_seq
                        template< typename T = null_observer<utils::int_t> >
                        struct perm_mappings_seq : public field<utils::int_t,T> {
                                //! ctor
                                perm_mappings_seq() : field<utils::int_t, T >( "perm_mappings_seq","perm_mappings" ) {
                                }
                                //! copy ctor
                                perm_mappings_seq( const perm_mappings_seq& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual perm_mappings_seq<T>* clone() const { return new perm_mappings_seq<T>( *this );  }
                                //! create new instance
                                virtual perm_mappings_seq<T>* create() const { return new perm_mappings_seq<T>(); }

                        };


                        //! field grp
                        template< typename T = null_observer<utils::int_t> >
                        struct grp : public field<utils::int_t,T> {
                                //! ctor
                                grp() : field<utils::int_t, T >( "grp","perm_mappings" ) {
                                }
                                //! copy ctor
                                grp( const grp& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual grp<T>* clone() const { return new grp<T>( *this );  }
                                //! create new instance
                                virtual grp<T>* create() const { return new grp<T>(); }

                        };


                        //! field perm
                        template< typename T = null_observer<utils::int_t> >
                        struct perm : public field<utils::int_t,T> {
                                //! ctor
                                perm() : field<utils::int_t, T >( "perm","perm_mappings" ) {
                                }
                                //! copy ctor
                                perm( const perm& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual perm<T>* clone() const { return new perm<T>( *this );  }
                                //! create new instance
                                virtual perm<T>* create() const { return new perm<T>(); }

                        };

                };

        } // namspace TABLES 

} // namespace SQL 

#endif //  _SQL_TABLES_PERM_MAPPINGS_H_
