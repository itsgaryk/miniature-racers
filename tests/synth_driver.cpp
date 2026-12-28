/* Plays a tune into a file of 16-bit stereo samples: synth_driver <instruments> <tune> <output> [seconds] */
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>

#include "../windows/display/synth.h"

static std::vector<uint8_t> Read(const char *path)
{
    std::ifstream file(path, std::ios::binary);
    return { std::istreambuf_iterator<char>(file), {} };
}

int main(int count, char **arguments)
{
    if (count < 4)
        return 2;
    const auto instruments = Read(arguments[1]), notes = Read(arguments[2]);
    synth::Bank bank;
    synth::Tune tune;
    if (!bank.Load(instruments.data(), instruments.size()))
        return puts("bad instruments"), 1;
    if (!tune.Load(notes.data(), notes.size()))
        return puts("bad tune"), 1;
    printf("length %.3f\n", tune.length);
    const double most = count > 4 ? atof(arguments[4]) : tune.length + 10;
    synth::Player player(bank, std::move(tune));
    std::ofstream output(arguments[3], std::ios::binary);
    int16_t samples[2 * 441];
    int blocks = 0;
    for (; !player.IsOver() && blocks < most * 100; blocks++)
    {
        player.Render(samples, 441);
        output.write((const char *)samples, sizeof(samples));
    }
    printf("over %d after %.2f\n", player.IsOver(), blocks / 100.0);
}
