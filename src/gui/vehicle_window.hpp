#ifndef VEHICLE_WINDOW_HPP
#define VEHICLE_WINDOW_HPP

#include <QWidget>
#include <QPushButton>

#include <memory>

class QListWidget;
class QLabel;
class QComboBox;
class QLineEdit;
class QSpinBox;

class json_repository;
class protection_application;

class vehicle_window final : public QWidget {
    Q_OBJECT

private:
    std::unique_ptr<json_repository> json_repository_;
    std::unique_ptr<protection_application> application_;

    QListWidget* vehicle_list_;
    QLabel* count_label_;
    QLabel* total_label_;
    QLabel* status_label_;
    QLabel* specific_label_;

    QComboBox* type_combo_;
    QLineEdit* plate_edit_;
    QLineEdit* model_edit_;

    QSpinBox* year_spin_;
    QSpinBox* specific_value_spin_;

    QPushButton* add_button;
    QPushButton* remove_button;

    void refresh_list();
    void add_vehicle();
    void remove_vehicle();
    void save_vehicles();
    void load_vehicles();
    void calculate_total();
    void update_specific_label();
    void set_status(const QString& message);

public:
    explicit vehicle_window(QWidget* parent = nullptr);
    ~vehicle_window() override;
};

#endif