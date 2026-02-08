#include <iostream>
#include <vector>
#include <bitset>
#include <unordered_map>

std::vector<int> sieve_of_eratosthenes(int n) 
{
    std::vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false; 

    for (int p = 2; p * p <= n; ++p) 
    {
        if (is_prime[p]) 
        {
            for (int i = p * p; i <= n; i += p) 
            {
                is_prime[i] = false;
            }
        }
    }
    std::vector<int> primes;
    for (int p = 2; p <= n; ++p) 
    {
        if (is_prime[p]) 
        {
            primes.push_back(p);
        }
    }

    return primes;
}

std::bitset<7> number_to_bitset(int number)
{
    std::bitset<7> used{"0000000"};
    while (number > 0) 
    {
        int currentDigit = number % 10; 
        if ((currentDigit == 0) or (currentDigit == 4) or (currentDigit == 9)) 
        {
            used.reset();
            return used;
        }
        else
        {
            switch(currentDigit)
            {
                case 1:
                    if (used[0] == true)
                    {
                        used.reset();
                        return used;
                    }
                    used[0] = true;
                    break;
                case 2:
                    if (used[1] == true)
                    {
                        used.reset();
                        return used;
                    }
                    used[1] = true;
                    break;
                case 3:
                    if (used[2] == true)
                    {
                        used.reset();
                        return used;
                    }
                    used[2] = true;
                    break;
                case 5:
                    if (used[3] == true)
                    {
                        used.reset();
                        return used;
                    }
                    used[3] = true;
                    break;
                case 6:
                    if (used[4] == true)
                    {
                        used.reset();
                        return used;
                    }
                    used[4] = true;
                    break;
                case 7:
                    if (used[5] == true)
                    {
                        used.reset();
                        return used;
                    }
                    used[5] = true;
                    break;
                case 8:
                    if (used[6] == true)
                    {
                        used.reset();
                        return used;
                    }
                    used[6] = true;
                    break;
            }
        }
        number /= 10;
    }

    return used;
}


void find_combinations(const std::unordered_map<std::bitset<7>, int>& sets, const std::bitset<7>& target_mask, std::vector<std::bitset<7>>& current_combination, std::size_t start_index, int& total) 
{
    std::bitset<7> combined_mask;
    for (const auto& mask : current_combination) 
    {
        combined_mask |= mask;
    }
    if (combined_mask == target_mask) 
    {
        int product = 1;
        for (const auto& mask : current_combination) 
        {
            product *= sets.at(mask);
        }
        total += product;
        return;
    }

    for (std::size_t i = start_index; i < sets.size(); ++i) 
    {
        auto it = std::next(sets.begin(), i);
        const std::bitset<7>& mask = (*it).first;

        bool overlaps = false;
        for (const auto& m : current_combination) 
        {
            if ((m & mask).any()) 
            {
                overlaps = true;
                break;
            }
        }

        if (!overlaps) 
        {
            current_combination.push_back(mask);
            find_combinations(sets, target_mask, current_combination, i + 1, total);
            current_combination.pop_back();
        }
    }
}



// int main() 
// {
//     int n = 8765321;

//     std::vector<int> primes = sieve_of_eratosthenes(n);

//     std::bitset<7> zeros{"0000000"};

//     std::unordered_map<std::bitset<7>, std::vector<int>> sets;

//     std::unordered_map<std::bitset<7>, int> needed_stuff;

//     std::bitset<7> bitset{};

//     std::bitset<7> good_bitset{"1111111"};

//     for (auto prime: primes)
//     {
//         bitset = number_to_bitset(prime);
//         if (bitset == zeros)
//         {

//         }
//         else
//         {
//             sets[bitset].push_back(prime);
//         }
//     }

//     for (auto nod: sets)
//     {
//         needed_stuff.insert({nod.first, nod.second.size()});
//     }

//     for (auto nod: needed_stuff)
//     {
//         std::cout << nod.first << ", " << nod.second << std::endl;
//     }

//     std::bitset<7> good_mask{"1111111"};

//     int total = 0;

//     std::vector<std::bitset<7>> current_combination;

//     find_combinations(needed_stuff, good_mask, current_combination, 0, total);

//     std::cout << "Общее количество подходящих комбинаций: " << total << std::endl;



//     return 0;
// }