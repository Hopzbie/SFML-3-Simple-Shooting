// library
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

// main program
int main()
{
    // parameters
    float velocity = 600.f;
    float radius   = 20.f;
    
    // containers
    constexpr int n         = 10;
    int           current   = 0;
    bool          active[n] = {};
    float         x[n]      = {};

    // create window
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Title");

    // disable key repeat
    window.setKeyRepeatEnabled(false);

    // create shape
    sf::CircleShape shape(radius);
    shape.setOrigin({radius, radius});

    // sound
    sf::SoundBuffer buffer("Sounds/Gun.mp3");
    sf::Sound       sound(buffer);

    // start clock
    sf::Clock clock;

    // window loop
    while (window.isOpen())
    {
        // delta time
        float dt = clock.getElapsedTime().asSeconds();
        if (dt >= 1.f / 60.f)
        {
            clock.restart();

            // handle events
            while (auto event = window.pollEvent())
            {
                // on close button release
                if (event->is<sf::Event::Closed>())
                {
                    // close window
                    window.close();
                }

                // on window resize
                else if (auto resized = event->getIf<sf::Event::Resized>())
                {
                    // update view
                    window.setView(sf::View(sf::FloatRect({0.f, 0.f}, sf::Vector2f(resized->size))));
                }

                // on key press
                else if (auto key = event->getIf<sf::Event::KeyPressed>())
                {
                    // shoot
                    if (not active[current] and key->scancode == sf::Keyboard::Scan::Space)
                    {
                        // play sound
                        sound.play();

                        // set active & initial position
                        active[current] = true;
                        x     [current] = -radius;

                        // next
                        current++;
                        if (current >= n)
                            current = 0;
                    }
                }
            }

            // move
            for (int i = 0;  i < n;  i++)
            {
                if (active[i])
                {
                    // update position (constant velocity)
                    x[i] += velocity * dt;

                    // set inactive when moving out of window
                    if (x[i] >= window.getSize().x + radius)
                        active[i] = false;
                }
            }

            // fill window with color
            window.clear(sf::Color(64, 64, 64));

            // draw
            for (int i = 0;  i < n;  i++)
            {
                if (active[i])
                {
                    shape.setPosition({x[i], window.getSize().y/2.f});
                    window.draw(shape);
                }
            }

            // update display
            window.display();
        }
    }

    // program end successfully
    return 0;
}