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
                struct modules : public table {
		    modules() : table("modules") { }
                        // id
                        struct id_v : public valued_field<UTILS::int_t> {
                                id_v( const id_v& ptr) : valued_field<UTILS::int_t>( ptr )  { }
                                id_v() : valued_field<UTILS::int_t>( "id","modules" ) { }
                                virtual id_v* clone() const { return new id_v( *this );  }
                                virtual id_v* create() const { return new id_v(); }

                        };
                        template<class T>
                        struct id_n : public notifying_field<T,UTILS::int_t> {
                                id_n( const id_n& ptr) : notifying_field<T,UTILS::int_t>( ptr )  { }
                                id_n( T *notify = 0 ) : notifying_field<T,UTILS::int_t>( "id","modules",notify ) { }
                                virtual id_n* clone() const { return new id_n<T>( *this ); }
                                virtual id_n* create() const {
                                        return new id_n<T>();
                                }
                        };
                        // modules_seq
                        struct modules_seq_v : public valued_field<UTILS::int_t> {
                                modules_seq_v( const modules_seq_v& ptr) : valued_field<UTILS::int_t>( ptr )  { }
                                modules_seq_v() : valued_field<UTILS::int_t>( "modules_seq","modules" ) { }
                                virtual modules_seq_v* clone() const { return new modules_seq_v( *this );  }
                                virtual modules_seq_v* create() const { return new modules_seq_v(); }

                        };
                        template<class T>
                        struct modules_seq_n : public notifying_field<T,UTILS::int_t> {
                                modules_seq_n( const modules_seq_n& ptr) : notifying_field<T,UTILS::int_t>( ptr )  { }
                                modules_seq_n( T *notify = 0 ) : notifying_field<T,UTILS::int_t>( "modules_seq","modules",notify ) { }
                                virtual modules_seq_n* clone() const { return new modules_seq_n<T>( *this ); }
                                virtual modules_seq_n* create() const {
                                        return new modules_seq_n<T>();
                                }
                        };
                        // code
                        struct code_v : public valued_field<UTILS::str_t> {
                                code_v( const code_v& ptr) : valued_field<UTILS::str_t>( ptr )  { }
                                code_v() : valued_field<UTILS::str_t>( "code","modules" ) { }
                                virtual code_v* clone() const { return new code_v( *this );  }
                                virtual code_v* create() const { return new code_v(); }

                        };
                        template<class T>
                        struct code_n : public notifying_field<T,UTILS::str_t> {
                                code_n( const code_n& ptr) : notifying_field<T,UTILS::str_t>( ptr )  { }
                                code_n( T *notify = 0 ) : notifying_field<T,UTILS::str_t>( "code","modules",notify ) { }
                                virtual code_n* clone() const { return new code_n<T>( *this ); }
                                virtual code_n* create() const {
                                        return new code_n<T>();
                                }
                        };
                        // name
                        struct name_v : public valued_field<UTILS::str_t> {
                                name_v( const name_v& ptr) : valued_field<UTILS::str_t>( ptr )  { }
                                name_v() : valued_field<UTILS::str_t>( "name","modules" ) { }
                                virtual name_v* clone() const { return new name_v( *this );  }
                                virtual name_v* create() const { return new name_v(); }

                        };
                        template<class T>
                        struct name_n : public notifying_field<T,UTILS::str_t> {
                                name_n( const name_n& ptr) : notifying_field<T,UTILS::str_t>( ptr )  { }
                                name_n( T *notify = 0 ) : notifying_field<T,UTILS::str_t>( "name","modules",notify ) { }
                                virtual name_n* clone() const { return new name_n<T>( *this ); }
                                virtual name_n* create() const {
                                        return new name_n<T>();
                                }
                        };
                        // description
                        struct description_v : public valued_field<UTILS::str_t> {
                                description_v( const description_v& ptr) : valued_field<UTILS::str_t>( ptr )  { }
                                description_v() : valued_field<UTILS::str_t>( "description","modules" ) { }
                                virtual description_v* clone() const { return new description_v( *this );  }
                                virtual description_v* create() const { return new description_v(); }

                        };
                        template<class T>
                        struct description_n : public notifying_field<T,UTILS::str_t> {
                                description_n( const description_n& ptr) : notifying_field<T,UTILS::str_t>( ptr )  { }
                                description_n( T *notify = 0 ) : notifying_field<T,UTILS::str_t>( "description","modules",notify ) { }
                                virtual description_n* clone() const { return new description_n<T>( *this ); }
                                virtual description_n* create() const {
                                        return new description_n<T>();
                                }
                        };
                };

        } // namspace TABLES 

} // namespace SQL 

#endif // _SQL_TABLES_H_
