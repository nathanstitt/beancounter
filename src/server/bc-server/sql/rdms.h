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

#ifndef SQL_H_FLAG
#define SQL_H_FLAG

#include "bc-server/sql/sql_ptr.h"
#include "bc-server/utils/misc_functors.h"
#include <string>
#include "bc-server/utils/log.h"

extern "C" { 
#include "postgresql/libpq-fe.h"
}

#include <ostream>
#include <streambuf>
#include <iostream>

#include <omniORB4/CORBA.h>
#include <omniORB4/omniORB.h>



//!  The SQL namespace
/*!
  Holds all resources associated with accessing a RDMS
*/
namespace SQL {

	//!  The base sql class.
	/*!
	  the sql class is a singleton, meaning that only
	  a limited number of instances of it is created.  It is accesed by createing an instance of the lightweight
	  sql_ptr class, which handles aquiring on ctor and releaseing the sql connection in dtor.
	  As a general rule the sql_ptr class should only be created on the stack, not heap, as a sql connection will be
	  leaked if the sql_ptr is not destroyed.
	  <pre><code>
	  SQL::sql_ptr sql;
	  sql->exec("DELETE from very_important_table");
	  </pre></code>
	  This class is meant to be written in a database generic method, so that we 
	  can switch to different RDMS if nessecery.
	*/
	class sql : public std::ostream {
		friend class sql_ptr;
	public:

		//! For all sql operations that do not return rows.
		/*! This is for inserts where the value of the sequence column is not needed to be known,
		  updates, deletes, anything that does not return rows.  
		  However, DO NOT start or end a transaction using this method, 
		  rather use the begin or end trans methods so that overlapping transactions can
		  be advoided.
		*/
		bool exec();


		//! Begin a transaction. 
		/*!
		  @return true if transaction began successfully, false if it failed
		  ( most likely becouse the handle was already in a transaction )
		*/
	        bool begin_trans();

		//! commit a transaction. 
		/*! 
		  @return true if transaction commited successfully, false if it failed
		  ( most likely becouse the one of the operations in the transaction failed )
		*/
		bool commit_trans();

		//! Aborts a transaction. 
		/*!
		  @return true if transaction aborted successfully, false if it failed
		  abort_trans() should never fail
		*/
		bool abort_trans();

		//! Is a transaction still open?
		/*! 
		  Convienience function to tell whether a transaction is currently open.
		  @return true if in transaction, false if not
		*/
		bool in_trans();
		
		//! Quote a string
		/*! 
		  safely quotes a string for use in a sql statement.  The actual characters that
		  are quoted may differ based on what RDMS is in use and it's quoting conventions.
		  Enclose the string in border quotes if enclose is true (the default).
		  @param st string to quote
		  @param enclose should string be enclosed in border quotes
		  @return quoted string
		*/		
		static std::string quote(const std::string& st, bool enclose=true);

		//! ping
		//! check connection to determine if it is valid
		bool ping();
		
		//! return a field in the proper format to get a unix epoch date in response to a select
		/*! 
		  @param field field to use
		  @return string formated for proper date format
		*/
		static std::string epoch_date(const std::string& field);

		//! abandon stored sql statement set with streams operators
		void abandon_statement();


		//! For sql inserts where the value of the sequence column from the new row is needed
		/*!
		 this has a slightly higher overhead than just calling exec(), so if you don't need the sequence value,
		 just use exec()
		 @param sequence sequence to be checked
		 @return value of sequence
		*/
		template <class T>
		bool insert( const std::string& sequence , T &container){
			bool ret_val = this->exec();
			if ( ret_val && ( ! sequence.empty() ) ) {
				(*this) << "select currval(" << this->quote( sequence ) << ")";
				container = this->single_value();
			}
			return ret_val;
		}


		//! place values from first row selected by sqlstmt into container
		template <class T>
		int select_one( T &container ) {
			std::string sqlstmt = buffer_.flush();
			(* LOG(LOG_DEBUG,"sql") ) << "selecting: " << sqlstmt << "\n";
			int num_vals = 0;
			PGresult *res = PQexec( conn, sqlstmt.c_str() );
			if (PQresultStatus(res) == PGRES_TUPLES_OK) {
				if ( PQntuples(res) ) {
					for ( ; num_vals < PQnfields(res); num_vals++){
						(*container) =  PQgetvalue(res, 0, num_vals );
						container++;
					}
				}
			}  else {
				this->log_error( sqlstmt,res );
			}
			PQclear(res);
			return num_vals;
		}

		//! place values from all rows selected by sqlstmt into containers
		template <class CONTAINER, class ROW >
		std::pair<int,int> select( CONTAINER &container, const ROW &example_row ) {
			typedef ROW row_container;
			typedef typename row_container::iterator iterator;
			typedef typename iterator::value_type it_t;
			int num_vals = 0;
			std::string sqlstmt = buffer_.flush();
			(* LOG(LOG_DEBUG,"sql") ) << "selecting: " << sqlstmt << "\n";

			PGresult *res = PQexec( conn, sqlstmt.c_str() );
			int x = 0;
			int y = 0;

			if ( PQresultStatus(res) == PGRES_TUPLES_OK ) {
				int num_fields = PQnfields(res);
				for ( ; x < PQntuples(res); x++ ) {
					row_container *row = new row_container(example_row);
				
					y = 0;
					for ( iterator it = row->begin(); it != row->end(); it++ ){
						// FIXME, this is broken at present
						if ( UTILS::is_pointer< it_t >::value ) {

							(*(*it)) = PQgetvalue(res, x,y++ );
						} else {
							(*(*it)) = PQgetvalue(res, x,y++ );
						}
					}
					container.push_back( row );
				}
			} else {
				this->log_error( sqlstmt,res );
			}
			PQclear(res);
			return std::pair<int,int>(x,y);
		}

		//! return only the first field from the first row of a sql select statement
		std::string single_value();
		
		std::string error_msg();

		//! destructor
		~sql();
	private:
		std::string last_error_;
		//! log error message
		void log_error( const std::string& sqlstmt,const PGresult *res );
		sql();
		static sql* handle();
		bool release();
		bool connect();

		//! The postgres connection.
		PGconn     *conn;

		//! are we in a transaction or no?
		bool in_trans_;

		//! Constructor
		/*! The sql::sql constructor, notice that this is the only one, 
		  and it takes no arguments, as all configuration comes from our
		  xml encoded config file */

		//! are we connected to the RDMS?
		bool connected_;

		class sql_stmt_buffer : public std::streambuf {
		public:
			sql_stmt_buffer();
			std::string flush();
			std::string curval();
			void abandon();
		private:
			int overflow(int c);
			std::string buffer_;
		};

		sql_stmt_buffer buffer_;
	};

}


  
#endif // SQL_H_FLAG
