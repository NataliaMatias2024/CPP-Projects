/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namatias <namatias@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 11:16:44 by namatias          #+#    #+#             */
/*   Updated: 2026/12/18 20:51:44 by namatias         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef	BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <iostream>
#include <fstream>
#include <map>
#include <string>

class BitcoinExchange
{
	private:
		std::string							_error;
		std::ifstream						_input;
		const std::string					_fileName;
		std::map<std::string, double>		_mapDataBase;

		bool checkFileOpen();
		bool loadDataBase();
		bool failDb(int);
		bool validDate(const std::string&);
		bool isAllDigit(const std::string&);
		bool dateExists(int, int, int);
		bool validValue(const std::string&);
		bool processInput();
		void exchange(const std::string&, double);

		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange&);
		BitcoinExchange& operator=(const BitcoinExchange&);
	public:
		~BitcoinExchange();
		BitcoinExchange(const std::string&);

		int	run();
};

#endif