/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/* 
 * $Id$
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


#include "bc-server/sql/rdms.h"
#include "bc-server/utils/config_ptr.h"
#include "bc-server/utils/signals.h"

#include <iostream>
#include <sstream>
#include <queue>
#include <map>
#include <string.h>
#include <omnithread.h>

using namespace sql;

typedef std::queue<class sql::rdms*> queue_type;

static queue_type bench_warmers;

const queue_type::size_type max_spare_handlers = 5;

static omni_mutex sql_queue_mutex;

bool 
rdms::exec() {
	bool ret_val=true;
	(* LOG(LOG_DEBUG,"rdms") ) << "exec: " << buffer_.curval();
	std::string sqlstmt = buffer_.flush();
	PGresult *res = PQexec( conn, sqlstmt.c_str() );
	if (PQresultStatus(res) != PGRES_COMMAND_OK) {
		ret_val=false;
        } else {
		this->log_error(sqlstmt,res);
	}
	(* LOG(LOG_DEBUG,"rdms") ) << "\nRet: " << ret_val << "\n";
	PQclear(res);
	return ret_val;
}



bool
rdms::begin_trans() {
	bool ret_val=false;
	if (!in_trans_){
		PGresult *res = PQexec( conn, "BEGIN TRANSACTION" );
		if (PQresultStatus(res) == PGRES_COMMAND_OK) {
			ret_val = true;
			in_trans_=true;
 		} else {
			this->log_error("BEGIN TRANSACTION",res);
		}
	} else {
		ret_val=false;
	}
	return ret_val;
}


bool
rdms::commit_trans() {
	bool ret_val=false;
	if (in_trans_){
		PGresult *res = PQexec( conn, "COMMIT TRANSACTION");
		if (PQresultStatus(res) == PGRES_COMMAND_OK) {
			ret_val=true;
		} else {
			this->log_error("COMMIT TRANSACTION",res);
		}
		in_trans_=false;
	}
	return ret_val;
}


bool
rdms::abort_trans() {
	bool ret_val=false;

	if ( in_trans_ ){
		PGresult *res = PQexec( conn, "ABORT TRANSACTION");
		if (PQresultStatus(res) == PGRES_COMMAND_OK) {
			ret_val = true;
			in_trans_ = false;
 		} else {
			this->log_error("ABORT TRANSACTION",res);
		}
	} else {
		ret_val=false;
	}
	return ret_val;
}


bool 
rdms::in_trans() {
	return in_trans_;
}

std::string 
rdms::quote(const std::string& st, bool enclose ) {
	std::string ret_val = st;
 	char *to = new char[ ( st.length() * 2 ) + 1 ];
 	PQescapeString ( to, st.c_str(), st.length() );
 	if ( enclose ){
 		ret_val = "'";
 		ret_val += to;
 		ret_val += "'";
 	} else {
 		ret_val = to;
 	}
 	delete ( to );
	return ret_val;
}

bool
rdms::ping(){
	if ( PQstatus(conn) == CONNECTION_OK) {
		connected_=true;
	} else {
		connected_=false;
	}
	return connected_;
}

std::string
rdms::epoch_date(const std::string& field){
	return "date_part('epoch',"+field+")";
}

void
rdms::abandon_statement(){
	buffer_.abandon();
}

std::string
rdms::single_value () {
	std::string ret_val;
	std::string sqlstmt = buffer_.flush();
	PGresult *res = PQexec( conn, sqlstmt.c_str() );
	if (PQresultStatus(res) == PGRES_TUPLES_OK) {
		ret_val = PQgetvalue(res, 0, 0);
	} else {
		this->log_error(sqlstmt,res);
	}
	PQclear(res);
	return ret_val;
}

std::string
rdms::insert( const std::string& sequence ){
	std::string ret_val;
	if ( this->exec() && ( ! sequence.empty() ) ) {
		(*this) << "select currval(" << this->quote( sequence ) << ")";
		ret_val = this->single_value();
	}
	return ret_val;
}



rdms::~rdms() {
	PQfinish(conn);
}

rdms::rdms() :
	// seems silly/dangerous to to do this, as output_buffer 
	// isn't defined yet, but is needed to keep gcc 3.x happy
	std::ostream( &buffer_ )
{
	this->rdbuf( &buffer_ );
	connected_=connect();
}

rdms*
rdms::handle () {
	rdms* ret_val;
	sql_queue_mutex.lock();
	if ( bench_warmers.empty() ) {
		ret_val = new rdms;
	} else {
		ret_val = bench_warmers.front();
		bench_warmers.pop();
	}

	for ( queue_type::size_type num_spares = bench_warmers.size();
	      num_spares > max_spare_handlers;
	      num_spares-- ) {

		rdms *handle = bench_warmers.front();
		bench_warmers.pop();
		delete (handle);

	}
	sql_queue_mutex.unlock();
	return ret_val;
}


bool
rdms::release(){
	this->abort_trans();
	this->abandon_statement();
	sql_queue_mutex.lock();
	bench_warmers.push( this );
	sql_queue_mutex.unlock();
	return in_trans_;
}


bool
rdms::connect() {
	in_trans_ = false; 
	std::string conn_string;

	utils::config_ptr config;
	utils::xml::node &root = config->get_root_node();

	utils::xml::node::const_iterator child(root.begin()), child_end(root.end());
	for (; child != child_end; ++child) {
		if ( ! strcmp (child->get_name(), "database" ) ) {
			utils::xml::node::const_iterator ch( (*child).begin()), child_end((*child).end());
			for (; ch != child_end; ++ch) {
				if ( ! ch->is_text() && ch->get_content() ) {
					conn_string += " ";
					conn_string += ch->get_name();
					conn_string += "=";
					conn_string += ch->get_content();
				}
			}
			break;
		}
	}
	



	(*LOG(LOG_DEBUG,"rdms") ) << "Attempting database connection useing connection string:\n     " << conn_string << "\n";
	conn = PQconnectdb( conn_string.c_str() );
	if ( PQstatus(conn) == CONNECTION_OK) {
		connected_=true;
	} else {
		(*LOG(LOG_FATAL,"rdms") ) << "Unable to connect to sql database using conection string: " 
					  << "    '" << conn_string << "'\n"
					  << "Error msg: \n"
					  << "    " << PQerrorMessage( conn ) 
					  << std::endl;
		utils::shutdown();
       	}


	return connected_;
}



rdms::sql_stmt_buffer::sql_stmt_buffer(){
	
}

std::string
rdms::sql_stmt_buffer::flush(){
	std::string ret_val = buffer_;
	buffer_="";
	return ret_val;
	
}
std::string
rdms::sql_stmt_buffer::curval(){
	return buffer_;
}

void
rdms::sql_stmt_buffer::abandon(){
	buffer_="";
}


int
rdms::sql_stmt_buffer::overflow(int c) {
	buffer_ += static_cast<char>(c);
	return c;
}

std::string
rdms::error_msg(){
	return last_error_;
}

void
rdms::log_error( const std::string& sqlstmt,const PGresult *res ){
	last_error_ = PQresultErrorMessage(res);
	(* LOG(LOG_ERR,"rdms") ) << "select statement\n" 
				  << sqlstmt 
				  << "\nfailed with error message:\n" 
				  << last_error_ << "\n";
}

	
bool
rdms::initialize(){
	callback cb;
	::utils::register_callback( cb );
	return true;
}

bool
rdms::callback::shutdown() {
	for ( queue_type::size_type num_spares = bench_warmers.size();   num_spares;  num_spares-- ) {
		rdms *handle = bench_warmers.front();
		bench_warmers.pop();
		delete (handle);
	}
	return true;
};

rdms::callback*
rdms::callback::clone() const {
	return new callback;
}

std::string
rdms::callback::name() const {
	return "rmds";
}
