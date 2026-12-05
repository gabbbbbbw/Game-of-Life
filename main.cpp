#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>
#include <algorithm>
#include <random>

using Grid = std::vector<int>;

int cellindex(const int column, const int row, const int gridcolumns) {
    return row * gridcolumns + column;
}

bool insidegrid(const int column, const int row, const int gridcolumns, const int gridrows) {
    return column >= 0 && column < gridcolumns && row >= 0 && row < gridrows;
}

void paintcell(Grid& cells,
    const sf::Vector2i mouseposition,
    const float cellsize,
    const int gridcolumns,
    const int gridrows,
    const bool isalive)
{
    const int column = mouseposition.x / static_cast<int>(cellsize);

    const int row = mouseposition.y / static_cast<int>(cellsize);
    
    if (insidegrid(column, row, gridcolumns, gridrows)) {
        cells[cellindex(column, row, gridcolumns)] = isalive;
    }
}
void randomisegrid(Grid& cells,std::mt19937& randomengine)
{
    std::bernoulli_distribution isalive(0.28);
    for (int& cell : cells)
    {
        cell=isalive(randomengine);
    }
}
void cleargrid(Grid& cells)
{
    std::fill(cells.begin(),cells.end(), 0);
}

int countneighbours(
    const Grid& cells,
    const int column,
    const int row,
    const int gridcolumns,
    const int gridrows)
{
    int neighbours{ 0 };

    for (int offsetrow{ -1 }; offsetrow <= 1; ++offsetrow)
    {
        for (int offsetcolumn{ -1 };
            offsetcolumn <= 1;
            ++offsetcolumn)
        {
            if (offsetcolumn == 0 && offsetrow == 0)
            {
                continue;
            }

            const int neighbourcolumn =
                column + offsetcolumn;

            const int neighbourrow =
                row + offsetrow;

            if (!insidegrid(
                neighbourcolumn,
                neighbourrow,
                gridcolumns,
                gridrows))
            {
                continue;
            }

            neighbours += cells[cellindex(
                neighbourcolumn,
                neighbourrow,
                gridcolumns
            )];
        }
    }

    return neighbours;
}

void updategeneration(
    Grid& cells,
    Grid& nextCells,
    const int gridcolumns,
    const int gridrows)
{
    for (int row{ 0 }; row < gridrows; ++row)
    {
        for (int column{ 0 }; column < gridcolumns; ++column)
        {
            const int index =
                cellindex(column, row, gridcolumns);

            const int neighbours =
                countneighbours(
                    cells,
                    column,
                    row,
                    gridcolumns,
                    gridrows
                );

            const bool isalive = cells[index] == 1;

            if (isalive)
            {
                nextCells[index] =
                    neighbours == 2 || neighbours == 3;
            }
            else
            {
                nextCells[index] = neighbours == 3;
            }
        }
    }

    cells.swap(nextCells);
}
int main()
{
    const unsigned int windowWidth{ 800u };
    const unsigned int windowHeight{ 800u };

    const float cellSize{ 20.f };

    const int gridColumns{ 40 };
    const int gridRows{ 40 };

    std::random_device randomDevice;
    std::mt19937 randomEngine(randomDevice());

    const float maximumDeltaTime{ 0.1f };

    sf::RenderWindow window(
        sf::VideoMode({ windowWidth, windowHeight }),
        "Conway's Game of Life"
    );

    window.setFramerateLimit(60);

    window.setKeyRepeatEnabled(false);

    sf::RectangleShape cell;
    cell.setSize({
        cellSize - 1.f,
        cellSize - 1.f
        });

    cell.setFillColor(sf::Color(40, 48, 60));
    Grid cells(gridColumns * gridRows, 0);
    Grid nextCells(gridColumns * gridRows, 0);

    bool ispaused{ true };

    float generationsPerSecond{ 8.f };
    float generationTimer{ 0.f };

    sf::Clock clock;

    while (window.isOpen())
    {
        float deltaTime = clock.restart().asSeconds();

        deltaTime = std::min(deltaTime,maximumDeltaTime);

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            if (const auto* keypressed =
                event->getIf<sf::Event::KeyPressed>())
            {
                if (keypressed->code == sf::Keyboard::Key::S)
                {
                    ispaused = true;

                    updategeneration(cells,nextCells,gridColumns,gridRows);
                }

                if (keypressed->code == sf::Keyboard::Key::Space)
                {
                    ispaused = !ispaused;
                }

                if (keypressed->code == sf::Keyboard::Key::Up)
                {
                    generationsPerSecond =std::min(generationsPerSecond + 1.f,60.f);
                }

                if (keypressed->code == sf::Keyboard::Key::Down)
                {
                    generationsPerSecond =std::max(generationsPerSecond - 1.f,1.f);
                }
                if (keypressed->code == sf::Keyboard::Key::R)
                {
                    randomisegrid(cells, randomEngine);
                    ispaused = true;
                }

                if (keypressed->code == sf::Keyboard::Key::C)
                {
                    cleargrid(cells);
                    ispaused = true;
                }
            }
        }
        const sf::Vector2i mouseposition =
            sf::Mouse::getPosition(window);

        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
        {
            paintcell(cells,mouseposition,cellSize,gridColumns,gridRows,true);
        }

        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
        {
            paintcell(cells,mouseposition,cellSize,gridColumns,gridRows,false);
        }

        window.clear(sf::Color(15, 18, 25));

        if (!ispaused)
        {
            generationTimer += deltaTime;

            const float generationInterval =1.f / generationsPerSecond;

            while (generationTimer >= generationInterval)
            {
                updategeneration(cells,nextCells,gridColumns,gridRows
                );

                generationTimer -= generationInterval;
            }
        }

        for (int row{ 0 }; row < gridRows; ++row)
        {
            for (int column{ 0 }; column < gridColumns; ++column)
            {
                const int index =
                    cellindex(column, row, gridColumns);

                if (cells[index] == 1)
                {
                    cell.setFillColor(sf::Color::Green);
                }
                else
                {
                    cell.setFillColor(sf::Color(40, 48, 60));
                }

                cell.setPosition({
                    column * cellSize,
                    row * cellSize
                    });

                window.draw(cell);
            }
        }

        window.display();
        
    }
    return 0;
}