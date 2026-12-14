/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: namatias <namatias@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 11:16:44 by namatias          #+#    #+#             */
/*   Updated: 2026/12/14 13:59:21 by namatias         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <fstream>

class BitcoinExchange
{
	private:
		std::ifstream	_input;
		const std::string		_fileName;

		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange&);
		BitcoinExchange& operator=(const BitcoinExchange&);
	public:
		~BitcoinExchange();
		BitcoinExchange(const std::string&);

		bool checkFileOpen();
		void run();
};
