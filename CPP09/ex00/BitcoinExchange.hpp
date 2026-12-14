/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namatias <namatias@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 11:16:44 by namatias          #+#    #+#             */
/*   Updated: 2026/12/14 16:57:51 by namatias         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <fstream>
#include <map>

class BitcoinExchange
{
	private:
		std::ifstream		_input;
		const std::string	_fileName;
		std::map<std::string, std::string> _mapData;

		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange&);
		BitcoinExchange& operator=(const BitcoinExchange&);
	public:
		~BitcoinExchange();
		BitcoinExchange(const std::string&);

		void run();
		bool checkFileOpen();
		bool loadDataBase(const std::string&);
};
