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

#ifndef _SQL_TABLES_GROUP_ADMINS_H_
#define _SQL_TABLES_GROUP_ADMINS_H_

#include "bc-server/sql/rdms.h"
#include "bc-server/sql/table.h"
#include "bc-server/sql/field.h"
#include "bc-server/utils/conversion_functors.h"

namespace sql {
        namespace tables {
                //! table group_admins
                struct group_admins : public table {
		    group_admins() : table("group_admins") { }

                        //! field id
                        template< typename T = null_observer<utils::int_t> >
                        struct id : public field<utils::int_t,T> {
                                //! ctor
                                id() : field<utils::int_t, T >( "id","group_admins" ) {
                                }
                                //! copy ctor
                                id( const id& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual id<T>* clone() const { return new id<T>( *this );  }
                                //! create new instance
                                virtual id<T>* create() const { return new id<T>(); }

                        };


                        //! field group_admins_seq
                        template< typename T = null_observer<utils::int_t> >
                        struct group_admins_seq : public field<utils::int_t,T> {
                                //! ctor
                                group_admins_seq() : field<utils::int_t, T >( "group_admins_seq","group_admins" ) {
                                }
                                //! copy ctor
                                group_admins_seq( const group_admins_seq& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual group_admins_seq<T>* clone() const { return new group_admins_seq<T>( *this );  }
                                //! create new instance
                                virtual group_admins_seq<T>* create() const { return new group_admins_seq<T>(); }

                        };


                        //! field grp
                        template< typename T = null_observer<utils::int_t> >
                        struct grp : public field<utils::int_t,T> {
                                //! ctor
                                grp() : field<utils::int_t, T >( "grp","group_admins" ) {
                                }
                                //! copy ctor
                                grp( const grp& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual grp<T>* clone() const { return new grp<T>( *this );  }
                                //! create new instance
                                virtual grp<T>* create() const { return new grp<T>(); }

                        };


                        //! field usr
                        template< typename T = null_observer<utils::int_t> >
                        struct usr : public field<utils::int_t,T> {
                                //! ctor
                                usr() : field<utils::int_t, T >( "usr","group_admins" ) {
                                }
                                //! copy ctor
                                usr( const usr& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual usr<T>* clone() const { return new usr<T>( *this );  }
                                //! create new instance
                                virtual usr<T>* create() const { return new usr<T>(); }

                        };

                };

        } // namspace tables 

} // namespace sql 

#endif //  _SQL_TABLES_GROUP_ADMINS_H_
