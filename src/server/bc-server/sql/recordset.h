/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/* 
 * sql.h - Thu Aug 30 15:08:03 2001
 * Copyright (C) 2001 Nathan Stitt  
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


#ifndef _SQL_RECORDSET_H_
#define _SQL_RECORDSET_H_

#include "bc-server/sql/field.h"
#include "bc-server/sql/table.h"
#include "bc-server/sql/row.h"
#include "bc-server/sql/sql.h"
#include "bc-server/sql/selector.h"
#include "bc-server/utils/tuples.h"
#include <list>


namespace SQL {
	template<class Tuple>
	class recordset {
		friend class sql;
	public:
		typedef typename Tuple::head_type head_type;
		typedef typename Tuple::tail_type tail_type;

		//! iterator
		typedef typename std::list<row<Tuple>* >::iterator iterator;
		//! const iterator
		typedef typename std::list<row<Tuple>* >::const_iterator const_iterator;

		recordset( const SQL::table& table) :
			table_(table)
		{

		}


		template<int Index>
		typename UTILS::tuples::element<Index,Tuple>::type*
		field(){
			return  &UTILS::tuples::get<Index>(tuple_);
		}

		inline bool empty(){
			return container_.empty();
		}
		bool exec( SQL::base_field *where = 0 ){
			this->free_container();

			std::list<std::string> fields;
			std::insert_iterator<std::list<std::string> > ii( fields, fields.begin());
			select_as_into_container< head_type, tail_type, std::insert_iterator<std::list<std::string> >  >( tuple_ , ii );

			SQL::sql_ptr sql;
			SQL::commas comma;
			(*sql) << "select ";
			for ( std::list<std::string>::iterator it = fields.begin(); fields.end() != it; it++ ) {
				(*sql) << comma  << (*it);
			}

			(*sql) << " from " << table_.table_name();

			if ( where )
				(*sql) << " where " << where->name() << " = " << SQL::sql::quote( where->string_get() );

			container<Tuple> insertor(this);
			sql::selector<container<Tuple> > selecter( sql );
			selecter.exec( insertor );
		}

		SQL::row<Tuple>*
		add_row(){
			SQL::row<Tuple>* ret_val = new SQL::row<Tuple>( tuple_,table_ );
			container_.push_back(ret_val);
			return ret_val;
		}

		//! const begin of results
		const_iterator begin() const{
			return container_.begin();
		}
		//! const end of results
		const_iterator  end() const {
			return container_.end();
		}
		//! begin of results
		iterator begin() {
			return container_.begin();
		}
		//! end of results
		iterator end(){
			return container_.end();
		}
		//! dtor
		~recordset(){
			this->free_container();
		}


	private:
		Tuple tuple_;
		// disallow copies, as don't wish to fight over
		// ownsership of pointers in container_
		recordset( const SQL::recordset<Tuple>& ); 
		std::list<SQL::row<Tuple>* > container_;
		SQL::table table_;


		template<typename T>
		struct container {
			typedef std::list<std::string> value_type;
			container( SQL::recordset<T> *parent ) :
				parent_(parent) { }
			inline void push_back ( std::list<std::string> *values ){
				SQL::row<T> *row = new SQL::row<T>(parent_->tuple_,parent_->table_);
				row->assign( *values );
				parent_->container_.push_back( row );
				delete values;
			}
			recordset<T> *parent_;
		};

		void free_container(){
			for ( iterator it = this->begin(); it != this->end(); it++ ){
				delete ( (*it) );
			}
			container_.clear();
		}

	};

}

#endif // _SQL_RECORDSET_H_
