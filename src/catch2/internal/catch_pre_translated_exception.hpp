
//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0
#ifndef CATCH_PRE_TRANSLATED_EXCEPTION_HPP_INCLUDED
#define CATCH_PRE_TRANSLATED_EXCEPTION_HPP_INCLUDED

#include <catch2/internal/catch_move_and_forward.hpp>

#include <exception>
#include <string>

namespace Catch {
    namespace Detail {

        /**
         * Wraps an exception that was already translated inside the scope
         * where it was caught, so that the translated message survives the
         * stack unwinding that happens afterwards.
         *
         * The reason this exists is that an exception object can refer to
         * state that is destroyed by the unwinding (e.g. a fixture), so
         * translating the message only after the unwinding has finished
         * would read freed state.
         */
        class PreTranslatedException : public std::exception {
            std::string m_translatedMessage;

        public:
            explicit PreTranslatedException( std::string&& translatedMessage ):
                m_translatedMessage( CATCH_MOVE( translatedMessage ) ) {}

            //! Message translated from the wrapped exception
            std::string const& translatedMessage() const {
                return m_translatedMessage;
            }

            const char* what() const noexcept override {
                return m_translatedMessage.c_str();
            }
        };

        /**
         * Translates the currently active exception and rethrows it as
         * a PreTranslatedException carrying the translated message.
         *
         * This is called from the test case invoker, while the fixture
         * and other state of the test case are still alive, so that the
         * message is not read from destroyed state later.
         *
         * Outlined so that it handles CATCH_CONFIG_DISABLE_EXCEPTIONS
         * for callers, same as Catch::throw_test_failure_exception.
         */
        [[noreturn]] void throwPreTranslatedException();

    } // namespace Detail
} // end namespace Catch

#endif // CATCH_PRE_TRANSLATED_EXCEPTION_HPP_INCLUDED
