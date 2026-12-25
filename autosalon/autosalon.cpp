#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Car
{
    string Name;
    int Year;
    double Engine;
    double Price;
};

//sorting
struct SortByName
{
    bool operator()(const Car& a, const Car& b) const
    {
        return a.Name < b.Name;
    }
};

struct SortByYear
{
    bool operator()(const Car& a, const Car& b) const
    {
        return a.Year < b.Year;
    }
};

struct SortByEngine
{
    bool operator()(const Car& a, const Car& b) const
    {
        return a.Engine < b.Engine;
    }
};

struct SortByPrice
{
    bool operator()(const Car& a, const Car& b) const
    {
        return a.Price < b.Price;
    }
};

//  searching
struct FindByName
{
    string name;

    FindByName(string n)
    {
        name = n;
    }

    bool operator()(const Car& car) const
    {
        return car.Name == name;
    }
};

struct FindByYear
{
    int year;

    FindByYear(int y)
    {
        year = y;
    }

    bool operator()(const Car& car) const
    {
        return car.Year == year;
    }
};

struct FindByEngine
{
    double engine;

    FindByEngine(double e)
    {
        engine = e;
    }

    bool operator()(const Car& car) const
    {
        return car.Engine == engine;
    }
};

struct FindByPrice
{
    double price;

    FindByPrice(double p)
    {
        price = p;
    }

    bool operator()(const Car& car) const
    {
        return car.Price == price;
    }
};

//deleting
struct DeleteByName
{
    string name;

    DeleteByName(string n)
    {
        name = n;
    }

    bool operator()(const Car& car) const
    {
        return car.Name == name;
    }
};

//working with cars
Car inputCar()
{
    Car car;

    cin.ignore();

    cout << "Enter car name: ";
    getline(cin, car.Name);

    cout << "Enter year: ";
    cin >> car.Year;

    cout << "Enter engine volume: ";
    cin >> car.Engine;

    cout << "Enter price: ";
    cin >> car.Price;

    return car;
}

void showCar(const Car& car)
{
    cout << "\nName: " << car.Name << endl;
    cout << "Year: " << car.Year << endl;
    cout << "Engine: " << car.Engine << endl;
    cout << "Price: " << car.Price << endl;
}

void showAll(vector<Car>& cars)
{
    if (cars.empty())
    {
        cout << "Car list is empty!" << endl;
        return;
    }

    for (const Car& car : cars)
    {
        showCar(car);
    }
}

int main()
{
    vector<Car> cars;

    int choice;

    do
    {
        cout << "\nCAR DEALERSHIP" << endl;
        cout << "1. Add car" << endl;
        cout << "2. Delete car" << endl;
        cout << "3. Show all cars" << endl;
        cout << "4. Sort cars" << endl;
        cout << "5. Search cars" << endl;
        cout << "0. Exit" << endl;

        cout << "Choose: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            Car car = inputCar();

            cars.push_back(car);

            cout << "Car added!" << endl;
            break;
        }
        case 2:
        {
            string name;

            cin.ignore();

            cout << "Enter car name to delete: ";
            getline(cin, name);

            int oldSize = cars.size();

            cars.erase(remove_if(cars.begin(), cars.end(), DeleteByName(name)), cars.end());

            if (cars.size() < oldSize)
            {
                cout << "Car deleted!" << endl;
            }
            else
            {
                cout << "Car not found!" << endl;
            }

            break;
        }
        case 3:
        {
            showAll(cars);
            break;
        }
        case 4:
        {
            int sortChoice;

            cout << "\n1. By name" << endl;
            cout << "2. By year" << endl;
            cout << "3. By engine volume" << endl;
            cout << "4. By price" << endl;

            cout << "Choose sorting: ";
            cin >> sortChoice;

            switch (sortChoice)
            {
            case 1:
                sort(cars.begin(), cars.end(), SortByName());
                break;
            case 2:
                sort(cars.begin(), cars.end(), SortByYear());
                break;
            case 3:
                sort(cars.begin(), cars.end(), SortByEngine());
                break;
            case 4:
                sort(cars.begin(), cars.end(), SortByPrice());
                break;

            default:
                cout << "Invalid choice!" << endl;
                break;
            }
            if (sortChoice >= 1 && sortChoice <= 4)
            {
                cout << "Cars sorted!" << endl;
                showAll(cars);
            }
            break;
        }
        case 5:
        {
            int searchChoice;

            cout << "\n1. Search by name" << endl;
            cout << "2. Search by year" << endl;
            cout << "3. Search by engine volume" << endl;
            cout << "4. Search by price" << endl;

            cout << "Choose search: ";
            cin >> searchChoice;

            switch (searchChoice)
            {
            case 1:
            {
                string name;

                cin.ignore();

                cout << "Enter car name: ";
                getline(cin, name);

                auto it = find_if(cars.begin(), cars.end(), FindByName(name));
                if (it != cars.end())
                {
                    showCar(*it);
                }
                else
                {
                    cout << "Car not found!" << endl;
                }

                break;
            }
            case 2:
            {
                int year;

                cout << "Enter year: ";
                cin >> year;

                auto it = find_if(cars.begin(), cars.end(), FindByYear(year));

                if (it != cars.end())
                {
                    showCar(*it);
                }
                else
                {
                    cout << "Car not found!" << endl;
                }

                break;
            }
            case 3:
            {
                double engine;

                cout << "Enter engine volume: ";
                cin >> engine;

                auto it = find_if(cars.begin(), cars.end(), FindByEngine(engine));

                if (it != cars.end())
                {
                    showCar(*it);
                }
                else
                {
                    cout << "Car not found!" << endl;
                }

                break;
            }
            case 4:
            {
                double price;

                cout << "Enter price: ";
                cin >> price;

                auto it = find_if(cars.begin(), cars.end(), FindByPrice(price));

                if (it != cars.end())
                {
                    showCar(*it);
                }
                else
                {
                    cout << "Car not found!" << endl;
                }

                break;
            }

            default:
                cout << "Invalid choice!" << endl;
            }

            break;
        }
        case 0:
        {
            cout << "Goodbye!" << endl;
            break;
        }
        default:
            cout << "Invalid choice!" << endl;
        }
    } while (choice != 0);

    return 0;
}
