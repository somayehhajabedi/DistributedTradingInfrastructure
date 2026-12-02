#include <zmq.hpp>
#include <iostream>
#include <unistd.h>

int main()
{
    zmq::context_t context{1};

    zmq::socket_t subscriber{
        context,
        zmq::socket_type::sub
    };

    subscriber.set(zmq::sockopt::subscribe, "");
    subscriber.connect("tcp://127.0.0.1:5555");

    std::cout << "[StrategyEngine] PID: "
              << getpid() << std::endl;

    while (true)
    {
        zmq::message_t message;

        if (subscriber.recv(message, zmq::recv_flags::none))
        {
            std::cout << "Received: "
                      << message.to_string()
                      << std::endl;
        }
    }
}
