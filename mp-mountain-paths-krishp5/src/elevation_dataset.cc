#include "elevation_dataset.hpp"


ElevationDataset::ElevationDataset(const std::string& filename,size_t width, size_t height){
    width_ = width;
    height_ = height;
    std::ifstream ifs(filename);

    data_ = std::vector(height, std::vector<int>(width_, 0));

    for(unsigned int i =0; i < height_; i++) {
        for(unsigned int j = 0; j < width_; j++) {
            int current = 0;
            if(ifs>>current) {
                data_.at(i).at(j) = current;
            }
            else {
                throw std::runtime_error("Something went wrong");
            }
        }
    }

    if(!ifs.eof()) {
        throw std::runtime_error("too big");
    }

    min_ele_ = data_[0][0];
    max_ele_ = data_[0][0];

    for(const auto& row : data_){
        for(int elem : row) {
            if(elem > max_ele_) {
                max_ele_ = elem;
            }
            if(elem < min_ele_) {
                min_ele_ = elem;
            }
        }
    }

}
size_t ElevationDataset::Width() const{
    return width_;
}

size_t ElevationDataset::Height() const{
    return height_;
}

int ElevationDataset::MaxEle() const {
    return max_ele_;
}

int ElevationDataset::MinEle() const {
    return min_ele_;
}

int ElevationDataset::DatumAt(size_t row, size_t col ) const {
    return data_[row][col];
}
const std::vector<std::vector<int> >& ElevationDataset::GetData() const {
    return data_;
}