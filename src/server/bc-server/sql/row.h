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


#ifndef _SQL_ROW_H_
#define _SQL_ROW_H_

#include "bc-server/sql/sql_ptr.h"
#include "bc-server/sql/recordset.h"
#include "bc-server/sql/base_field.h"
#include "bc-server/sql/table.h"
#include "bc-server/sql/commas.h"
#include "omnithread.h"

#include "bc-server/sql/functors.h"

#include <list>
#include <iterator>

namespace sql {
	//! a class to handle selecting, and then either inserting or updateing a record
	//! if a where clause is specified, record will be updated,
	//! otherwise an insert will be performed
	template <typename Tuple=null_field>
	class row {
	public:
		typedef typename Tuple::head_type head_type;
		typedef typename Tuple::tail_type tail_type;

		row( table table ):
			where_ ( 0 ),
			sequence_( 0 ),
			table_( table )
		{ }

		row( Tuple tuple,table table ):
			tuple_ (tuple),
			where_ ( 0 ),
			sequence_( 0 ),
			table_( table )
		{ }

		row ( const row<Tuple>& ptr ) :
			tuple_( ptr.tuple_ ),
			where_( ptr.where_ ),
                        sequence_( ptr.sequence_ ),
                        table_( ptr.table_ )
		{ }

		bool set_where( const base_field &where ){
			if ( where_ ){
				delete where_;
				where_ = 0;
			}
			where_ = where.clone();
			return true;
		}

		//! set sequence that should be checked if an insert
		//! is performed by write_values
		bool set_sequence( const base_field &sequence ){
			if ( sequence_ ) {
				delete sequence_;
				sequence_ = 0;
			}
			sequence_ = sequence.clone();
			return true;
		}

		//! write values to rdms
		bool write_values() {
			this->fill_list();
			bool ret_val = false;
			if ( ! where_ ){
				ret_val = this->do_update();
			} else {
				ret_val = this->do_insert();
			}
			return ret_val;
		}


		bool remove( const base_field &where ){
			sql_ptr sql;
			(*sql) << "delete from " << table_ << " where " << where.name() << " = " << sql->quote( where.string_get() );
			return  sql->exec();
		}
		
		bool remove () {
			sql_ptr sql;
			(*sql) << "delete from " << table_;
			if ( where_ ) {
				(*sql) << " where " << where_->name() << " = " << sql->quote( where_->string_get() );
			}
			return  sql->exec();
		}

		template<int Index>
		typename utils::tuples::element<Index,Tuple>::type*
		field(){
			return  &utils::tuples::get<Index>(tuple_);
		}

		inline bool assign( const std::list<std::string> &values ){
			assign_from_container< head_type,tail_type,std::list<std::string>::const_iterator >( tuple_,values.begin() );
			return true;
		}
		~row() {
			delete ( sequence_ );
			delete ( where_ );
		}

	private:
		Tuple tuple_;
		base_field *where_;
		base_field *sequence_;
		table table_;
		std::list<base_field*> fields_;

		void inline fill_list(){
			fields_.clear();
			std::insert_iterator<std::list<base_field*> > ii( fields_, fields_.begin());
			copy_ref_into_container< head_type, tail_type, std::insert_iterator<std::list<base_field*> >  >( tuple_ , ii );
		}

		bool do_insert(){
			bool ret_val = false;
			sql_ptr sql;
			commas comma;
			
			(*sql) << "insert into " << table_ << " (";
			for ( std::list<base_field*>::const_iterator field = fields_.begin(); fields_.end() != field ; field++ ){
				(*field)->lock();
				if ( (*field)->is_set() ) {
					(*sql) << comma << (*field)->name();
				}
			}

			if ( comma.times_called() ) {
				comma.reset();
				(*sql) << " ) values ( ";
				for ( std::list<base_field*>::iterator field = fields_.begin(); fields_.end() != field ; field++ ){
					if ( (*field)->is_set() ) {
						(*sql) << comma << (*field)->name();
					}
					(*sql) << comma << sql->quote ( (*field)->string_get() );
					(*field)->unlock();
				}
				(*sql) << ")";
				if (  sequence_ ) {
					sequence_->string_set( sql->insert( sequence_->name() ) );
					ret_val = ! sequence_->string_get().empty();
				} else {
					ret_val = sql->exec();
				}
			} else {
				for ( std::list<base_field*>::const_iterator field = fields_.begin(); fields_.end() != field ; field++ ){
					(*field)->unlock();
				}
			}
			return ret_val;
		}

		bool do_update(){
			bool ret_val = false;
			sql_ptr sql;
			commas comma;

			(*sql) << "update " << table_ << " set ";
			int num_modified = 0;
			for ( std::list<base_field*>::iterator field = fields_.begin(); fields_.end() != field ; field++ ){
				(*field)->lock();
				if ( (*field)->is_modified() ){
					num_modified++;
					(*sql) << comma << (*(*field)).name() << " = " << sql->quote( (*field)->final() );
				}
				(*field)->unlock();
			}
			(*sql) << "where " << where_->name() << " = " << sql->quote( where_->string_get() );
			if ( num_modified ){
				ret_val = sql->exec();
			} else {
				ret_val = true;
			}
			return ret_val;
		}
	
	

	};
}


#endif // _SQL_ROW_H_
