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

#ifndef _SQL_TABLES_USERS_H_
#define _SQL_TABLES_USERS_H_

#include "bc-server/sql/rdms.h"
#include "bc-server/sql/table.h"
#include "bc-server/sql/field.h"
#include "bc-server/utils/conversion_functors.h"

namespace sql {
        namespace tables {
                //! table users
                struct users : public table {
		    users() : table("users") { }

                        //! field id
                        template< typename T = null_observer<utils::int_t> >
                        struct id : public field<utils::int_t,T> {
                                //! ctor
                                id() : field<utils::int_t, T >( "id","users" ) {
                                }
                                //! copy ctor
                                id( const id& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual id<T>* clone() const { return new id<T>( *this );  }
                                //! create new instance
                                virtual id<T>* create() const { return new id<T>(); }

                        };


                        //! field users_seq
                        template< typename T = null_observer<utils::int_t> >
                        struct users_seq : public field<utils::int_t,T> {
                                //! ctor
                                users_seq() : field<utils::int_t, T >( "users_seq","users" ) {
                                }
                                //! copy ctor
                                users_seq( const users_seq& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual users_seq<T>* clone() const { return new users_seq<T>( *this );  }
                                //! create new instance
                                virtual users_seq<T>* create() const { return new users_seq<T>(); }

                        };


                        //! field login
                        template< typename T = null_observer<utils::str_t> >
                        struct login : public field<utils::str_t,T> {
                                //! ctor
                                login() : field<utils::str_t, T >( "login","users" ) {
                                }
                                //! copy ctor
                                login( const login& ptr) : field<utils::str_t,T >( ptr )  { }
                                //! clone field instance
                                virtual login<T>* clone() const { return new login<T>( *this );  }
                                //! create new instance
                                virtual login<T>* create() const { return new login<T>(); }

                        };


                        //! field password
                        template< typename T = null_observer<utils::str_t> >
                        struct password : public field<utils::str_t,T> {
                                //! ctor
                                password() : field<utils::str_t, T >( "password","users" ) {
                                }
                                //! copy ctor
                                password( const password& ptr) : field<utils::str_t,T >( ptr )  { }
                                //! clone field instance
                                virtual password<T>* clone() const { return new password<T>( *this );  }
                                //! create new instance
                                virtual password<T>* create() const { return new password<T>(); }

                        };


                        //! field last_login
                        template< typename T = null_observer<utils::int_t> >
                        struct last_login : public field<utils::int_t,T> {
                                //! ctor
                                last_login() : field<utils::int_t, T >( "last_login","users" ) {
                                        this->set_select_as( ::sql::rdms::epoch_date("last_login") );
                                }
                                //! copy ctor
                                last_login( const last_login& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual last_login<T>* clone() const { return new last_login<T>( *this );  }
                                //! create new instance
                                virtual last_login<T>* create() const { return new last_login<T>(); }

                        };


                        //! field created_on
                        template< typename T = null_observer<utils::int_t> >
                        struct created_on : public field<utils::int_t,T> {
                                //! ctor
                                created_on() : field<utils::int_t, T >( "created_on","users" ) {
                                        this->set_select_as( ::sql::rdms::epoch_date("created_on") );
                                }
                                //! copy ctor
                                created_on( const created_on& ptr) : field<utils::int_t,T >( ptr )  { }
                                //! clone field instance
                                virtual created_on<T>* clone() const { return new created_on<T>( *this );  }
                                //! create new instance
                                virtual created_on<T>* create() const { return new created_on<T>(); }

                        };


                        //! field disabled
                        template< typename T = null_observer<utils::bool_t> >
                        struct disabled : public field<utils::bool_t,T> {
                                //! ctor
                                disabled() : field<utils::bool_t, T >( "disabled","users" ) {
                                }
                                //! copy ctor
                                disabled( const disabled& ptr) : field<utils::bool_t,T >( ptr )  { }
                                //! clone field instance
                                virtual disabled<T>* clone() const { return new disabled<T>( *this );  }
                                //! create new instance
                                virtual disabled<T>* create() const { return new disabled<T>(); }

                        };

                };

        } // namspace tables 

} // namespace sql 

#endif //  _SQL_TABLES_USERS_H_
