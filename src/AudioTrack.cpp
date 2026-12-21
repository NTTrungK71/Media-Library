#include "AudioTrack.h"
#include <ostream>
#include <utility>

AudioTrack::AudioTrack(int id, std::string title, std::string artist, int durationSeconds, bool checkedOut)
    : MediaItem(id, std::move(title), checkedOut), artist(std::move(artist)), durationSeconds(durationSeconds) {}

void AudioTrack::displayDetails(std::ostream& os) const {
    os << "[AUDIO #" << getId() << "] " << getTitle()
       << (isCheckedOut() ? " (Checked out)" : " (Available)") << "\n"
       << "    Artist: " << artist << " | Duration: "; 
    [&os](int totalSeconds) {
        int minutes = totalSeconds / 60;
        int seconds = totalSeconds % 60;
        os << minutes << ":" << (seconds < 10 ? "0" : "") << seconds;
    }(durationSeconds);
}

double AudioTrack::calculateLateFee(int daysLate) const {
    const double feePerDay = 0.25; // Example late fee per day
    return (daysLate > 0) ? daysLate * feePerDay : 0.0;
}

std::unique_ptr<MediaItem> AudioTrack::clone() const {
    return std::make_unique<AudioTrack>(*this);
}

