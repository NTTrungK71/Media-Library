#pragma once
#include "MediaItem.h"

class AudioTrack : public MediaItem {
private:
    std::string artist;
    int durationSeconds;
public:
    AudioTrack(int id, std::string title, std::string artist, int durationSeconds, bool checkedOut = false);

    void displayDetails(std::ostream& os) const override;
    double calculateLateFee(int daysLate) const override;
    std::unique_ptr<MediaItem> clone() const override;
    std::string typeName() const override { return "AUDIO"; }
    std::vector<std::string> extraFields() const override { return {artist, std::to_string(durationSeconds)}; }
    
    const std::string& getArtist() const { return artist; }
    int getDurationSeconds() const { return durationSeconds; }
    
};
