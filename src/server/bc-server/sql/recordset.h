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
#include "bc-server/sql/sql_ptr.h"
#include "bc-server/utils/tuples.h"
#include <list>


namespace sql {
	template<class Tuple>
	class recordset {

	public:
		typedef typename Tuple::head_type head_type;
		typedef typename Tuple::tail_type tail_type;

		//! iterator
		typedef typename std::list<row<Tuple>* >::iterator iterator;
		//! const iterator
		typedef typename std::list<row<Tuple>* >::const_iterator const_iterator;

		recordset( const table& table) :
			table_(table)
		{

		}


		template<int Index>
		typename utils::tuples::element<Index,Tuple>::type*
		field(){
			return  &utils::tuples::get<Index>(tuple_);
		}
		inline typename std::list<row<Tuple>* >::size_type size() const {
			return container_.size();
		}
		inline bool empty() const {
			return container_.empty();
		}

		bool exec( base_field *where = 0 ){
			this->free_container();

			std::list<std::string> fields;
			std::insert_iterator<std::list<std::string> > ii( fields, fields.begin());
			select_as_into_container< head_type, tail_type, std::insert_iterator<std::list<std::string> >  >( tuple_ , ii );

			sql_ptr sql;
			commas comma;
			(*sql) << "select ";
			for ( std::list<std::string>::iterator it = fields.begin(); fields.end() != it; it++ ) {
				(*sql) << comma  << (*it);
			}

			(*sql) << " from " << table_.table_name();

			if ( where )
				(*sql) << " where " << where->name() << " = " << rdms::quote( where->string_get() );

			container<Tuple> insertor(this);
			rdms::selector<container<Tuple> > selecter( sql );
			std::pair<int,int> ret = selecter.exec( insertor );
			return ret.first;
		}

		row<Tuple>*
		add_row(){
			row<Tuple>* ret_val = new row<Tuple>( tuple_,table_ );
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
		recordset( const recordset<Tuple>& ); 
		std::list<row<Tuple>* > container_;
		table table_;


		template<typename T>
		struct container {
			typedef std::list<std::string> value_type;
			container( recordset<T> *parent ) :
				parent_(parent) { }
			inline void push_back ( std::list<std::string> *values ){
				row<T> *rw = new row<T>(parent_->tuple_,parent_->table_);
				rw->assign( *values );
				parent_->container_.push_back( rw );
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
