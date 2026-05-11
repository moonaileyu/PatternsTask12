#include <iostream>
#include <string>

using namespace std;

// State Pattern

class AudioState;
class AudioPlayer;

class AudioState
{
protected:
    AudioPlayer* player;

public:
    virtual ~AudioState() {}

    void setPlayer(AudioPlayer* p)
    {
        player = p;
    }

    virtual void start() = 0;
    virtual void stop() = 0;
    virtual void pause() = 0;

    virtual void showMode() = 0;
};

class AudioPlayer
{
    AudioState* currentState;
    string deviceName;

public:
    AudioPlayer(string name)
    {
        deviceName = name;
        currentState = nullptr;
    }

    ~AudioPlayer()
    {
        delete currentState;
    }

    void changeState(AudioState* newState)
    {
        if (currentState != nullptr)
        {
            delete currentState;
        }

        currentState = newState;

        currentState->setPlayer(this);
    }

    string getName()
    {
        return deviceName;
    }

    void start()
    {
        currentState->start();
    }

    void stop()
    {
        currentState->stop();
    }

    void pause()
    {
        currentState->pause();
    }

    void showMode()
    {
        currentState->showMode();
    }
};

class ActiveState : public AudioState
{
public:
    void start() override
    {
        cout << "Music already playing\n";
    }

    void stop() override;

    void pause() override;

    void showMode() override
    {
        cout << "Current mode: ACTIVE\n";
    }
};

class DisabledState : public AudioState
{
public:
    void start() override;

    void stop() override
    {
        cout << "Player stopped\n";
    }

    void pause() override
    {
        cout << "Cannot pause. Player is inactive\n";
    }

    void showMode() override
    {
        cout << "Current mode: STOPPED\n";
    }
};

class WaitingState : public AudioState
{
public:
    void start() override;

    void stop() override;

    void pause() override
    {
        cout << "Music paused\n";
    }

    void showMode() override
    {
        cout << "Current mode: PAUSED\n";
    }
};

void ActiveState::stop()
{
    cout << "Playback stopped\n";

    player->changeState(
        new DisabledState()
    );
}

void ActiveState::pause()
{
    cout << "Playback paused\n";

    player->changeState(
        new WaitingState()
    );
}

void DisabledState::start()
{
    cout << "Playback started\n";

    player->changeState(
        new ActiveState()
    );
}

void WaitingState::start()
{
    cout << "Resuming playback\n";

    player->changeState(
        new ActiveState()
    );
}

void WaitingState::stop()
{
    cout << "Paused track stopped\n";

    player->changeState(
        new DisabledState()
    );
}

int main()
{
    AudioPlayer* player =
        new AudioPlayer("Music Box");

    player->changeState(
        new DisabledState()
    );

    cout << "Player: "
        << player->getName()
        << endl;

    player->showMode();

    cout << endl;

    player->start();

    player->pause();

    player->start();

    player->stop();

    player->pause();

    delete player;

    return 0;
}