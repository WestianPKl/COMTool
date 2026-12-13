#pragma once

#include <cstdint>
#include <string>
#include <stdexcept>
#include <utility>
#include <future>
#include <chrono>
#include <thread>
#include <queue>
#include <atomic>
#include <algorithm>
#include "core/i_communicator.hpp"

class AsyncProtocol
{
    private:
        ICommunicator* protocol_handler_;
        std::queue<std::vector<uint8_t>> send_queue_;
        std::queue<std::vector<uint8_t>> receive_queue_;
        std::mutex communication_mutex_;
        std::atomic<bool> stop_communication_{false};
        std::thread communication_thread_;

        void communication_worker_()
        {
            std::vector<uint8_t> buffer(1024);
            size_t bytes_read = 0;

            while (!stop_communication_.load())
            {
                std::vector<uint8_t> data;
                std::unique_lock<std::mutex> lock(communication_mutex_);
                if (!send_queue_.empty())
                {
                    data = std::move(send_queue_.front());
                    send_queue_.pop();
                }
                lock.unlock();
                if (!data.empty()) {
                    protocol_handler_->send(data);
                }

                bytes_read = 0;
                if (protocol_handler_->receive(buffer, bytes_read))
                {
                    if (bytes_read > 0)
                    {
                        std::lock_guard<std::mutex> lock(communication_mutex_);
                        receive_queue_.emplace(
                            buffer.begin(),
                            buffer.begin() + bytes_read
                        );
                    }
                }
            }
        }

    public:
        explicit AsyncProtocol(ICommunicator& handler) : protocol_handler_{&handler} {}
        ~AsyncProtocol() {
            stop_communication_.store(true);
            if (communication_thread_.joinable()) {
                communication_thread_.join();
            }
            if (protocol_handler_ && protocol_handler_->is_connected()) {
                protocol_handler_->disconnect();
            }
        }

        bool connect()
        {
            if (protocol_handler_->is_connected()) {
                return true;
            }

            if (!protocol_handler_->connect()) {
                return false;
            }

            if (communication_thread_.joinable()) {
                return false;
            }

            stop_communication_.store(false);
            communication_thread_ = std::thread(&AsyncProtocol::communication_worker_, this);

            return true;
        }

        bool disconnect() { 
            stop_communication_.store(true);
            if (communication_thread_.joinable()) {
                communication_thread_.join();
            }
            if (!protocol_handler_->is_connected()) {
                return true;
            }
            return protocol_handler_->disconnect();
        }

        bool send_async(std::span<const uint8_t>data) { 
            if (!protocol_handler_) {
                return false;
            }

            if (!protocol_handler_->is_connected()) {
                return false;
            }

            std::lock_guard<std::mutex> lock(communication_mutex_);
            send_queue_.emplace(data.begin(), data.end());
            return true;
        }

        bool receive_nonblocking(std::span<uint8_t>data, size_t& bytes_read) { 
            bytes_read = 0;
            if (!protocol_handler_) {
                return false;
            }

            if (!protocol_handler_->is_connected()) {
                return false;
            }

            if (data.empty()) {
                return false;
            }

            std::lock_guard<std::mutex> lock(communication_mutex_);
            if (receive_queue_.empty()) {
                return false;
            }

            const auto& received_data = receive_queue_.front();

            if (data.size() < received_data.size()) { 
                return false;   
            }

            std::copy(
                received_data.begin(),
                received_data.end(),
                data.begin()
            );
            bytes_read = received_data.size();
            receive_queue_.pop();
            return true; 
        }

        unsigned int get_last_error() const { 
            if (!protocol_handler_) {
                return 0;
            }
            return protocol_handler_->get_last_error(); 
        }
         
        void set_protocol_handler(ICommunicator* handler) { 
            if (handler == nullptr) {
                throw std::invalid_argument("Invalid communicator");
            }

            if (protocol_handler_->is_connected()) {
                throw std::runtime_error("Cannot change protocol handler while connected");
            }

            protocol_handler_ = handler; 
        }
};