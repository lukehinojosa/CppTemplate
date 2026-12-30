#pragma once

#include <chrono>
#include <string>

#include "Caller.h"
#include "ControlChannel.h"
#include "SoundSender.h"
#include "StreamMessage.h"
#include "VideoSender.h"
#include "moonlight/Host.h"

namespace moonlight
{
    struct Shared;

    // Agrees with a phone on how a game is shown there, and looks after that until one of them ends it. The pictures
    // themselves go through the sender. Only Host's thread uses it.
    class Streamer
    {
    public:
        // Where each part is, or somewhere else if something has those already
        struct Place
        {
            net::Reach reach;
            std::uint16_t talkPort;
            std::uint16_t videoPort;
            std::uint16_t controlPort;
            std::uint16_t soundPort;
        };

        Streamer(Identity& identity, Shared& shared, VideoSender& sender, SoundSender& soundSender, const Place& place) : mIdentity(identity), mShared(shared), mSender(sender), mSoundSender(soundSender), mPlace(place) {}
        ~Streamer();
        Streamer(const Streamer&) = delete;
        Streamer& operator=(const Streamer&) = delete;

        // What Moonlight is told when it starts a game, or comes back to one
        std::string launch(const Caller& caller, const Request& request);
        std::string cancel(const Caller& caller);
        // If they've said something about the stream by now
        void hear(Caller& caller);
        // Waits that long for something to happen, but no longer
        void update(std::chrono::milliseconds most);

    private:
        using Clock = std::chrono::steady_clock;

        enum class Step
        {
            NONE,
            LAUNCHED,
            AGREED, // On everything, so it can begin
            LEAVING // It was told to, and may still have to hear it
        };

        // Empty when it makes sense, or what's wrong in words
        std::string read(const Request& request, ByteView certificate, StreamWish& wish, SoundPackets::Shape& sound) const;
        std::string answer(const StreamMessage& message);
        std::string setUp(const StreamMessage& message) const;
        std::string agree(const StreamMessage& message);
        void hearControl();
        // Tells whoever has the pictures how it stands
        void tell();
        void sayGoodbye();
        void end();

        Identity& mIdentity;
        Shared& mShared;
        VideoSender& mSender;
        SoundSender& mSoundSender;
        Place mPlace;
        ControlChannel mControl;
        StreamWish mWish;
        SoundPackets::Shape mSound; // The key of which is that of the whole stream
        Step mStep = Step::NONE;
        std::string mPhone; // Its address
        Bytes mCertificate; // Its own
        std::string mSecret; // It says this to the ports for video and sound
        std::uint32_t mControlNumber = 0;
        std::uint32_t mNumber = 0; // Of streams so far
        Clock::time_point mEnd{}; // If nothing happens until then
    };
}
