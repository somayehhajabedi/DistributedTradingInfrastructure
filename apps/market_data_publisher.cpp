#include <zmq.hpp>
#include <iostream>
#include <string>
#include <thread>
#include <chrono>

int main()
{
    zmq::context_t context{1};

    zmq::socket_t publisher{
        context,
        zmq::socket_type::pub
    };

    publisher.bind("tcp://127.0.0.1:5555");

    std::string message = "AAPL 150.25";

    while (true)
    {
        publisher.send(
            zmq::buffer(message),
            zmq::send_flags::none
        );

        std::cout << "Published: "
                  << message << std::endl;

        std::this_thread::sleep_for(
            std::chrono::seconds(1)
        );
    }
}
