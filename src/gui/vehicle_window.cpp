#include "vehicle_window.hpp"

#include <QComboBox>
#include <QFormLayout>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

#include <memory>
#include <string>
#include <exception>

#include "application/protection_application.hpp"
#include "errors/domain_errors.hpp"
#include "repositories/json_repository.hpp"

namespace {

QFrame* make_card(const QString& title, QLabel*& value)
{
auto* card = new QFrame;
card->setObjectName("statCard");

auto* layout = new QVBoxLayout(card);
layout->setContentsMargins(18, 14, 18, 14);
layout->setSpacing(4);

auto* title_label = new QLabel(title, card);
title_label->setObjectName("cardTitle");

value = new QLabel("0", card);
value->setObjectName("cardValue");

layout->addWidget(title_label);
layout->addWidget(value);

return card;


}

QPushButton* make_button(const QString& text, const QString& object_name = QString())
{
auto* button = new QPushButton(text);


if (!object_name.isEmpty()) {
    button->setObjectName(object_name);
}

return button;


}

}

vehicle_window::vehicle_window(QWidget* parent)
: QWidget(parent),
json_repository_(std::make_unique<json_repository>("vehicles_gui.json")),
application_(std::make_unique<protection_application>(*json_repository_)),
vehicle_list_(new QListWidget(this)),
count_label_(nullptr),
total_label_(nullptr),
status_label_(new QLabel(this)),
specific_label_(new QLabel("Portas:", this)),
type_combo_(new QComboBox(this)),
plate_edit_(new QLineEdit(this)),
model_edit_(new QLineEdit(this)),
year_spin_(new QSpinBox(this)),
specific_value_spin_(new QSpinBox(this))
{
setWindowTitle("Protection Vehicle System | TP3");
resize(1050, 680);
setMinimumSize(900, 600);


setStyleSheet(R"(
    QWidget {
        background: #f4f7fb;
        color: #172033;
        font-family: "Segoe UI";
        font-size: 14px;
    }

    QFrame#sidebar {
        background: #14213d;
        border-radius: 14px;
    }

    QLabel#brand {
        color: white;
        font-size: 22px;
        font-weight: 700;
    }

    QLabel#brandSub {
        color: #aebbd2;
        font-size: 12px;
    }

    QLabel#pageTitle {
        font-size: 26px;
        font-weight: 700;
    }

    QLabel#pageSub {
        color: #657189;
    }

    QFrame#statCard {
        background: white;
        border: 1px solid #e3e8f0;
        border-radius: 12px;
    }

    QLabel#cardTitle {
        color: #657189;
        font-size: 12px;
        font-weight: 600;
    }

    QLabel#cardValue {
        color: #14213d;
        font-size: 23px;
        font-weight: 700;
    }

    QFrame#panel {
        background: white;
        border: 1px solid #e3e8f0;
        border-radius: 12px;
    }

    QLineEdit,
    QComboBox,
    QSpinBox {
        background: white;
        border: 1px solid #ccd5e3;
        border-radius: 7px;
        padding: 7px 9px;
    }

    QLineEdit:focus,
    QComboBox:focus,
    QSpinBox:focus {
        border: 2px solid #356ae6;
    }

    QPushButton {
        background: #356ae6;
        color: white;
        border: none;
        border-radius: 7px;
        padding: 9px 14px;
        font-weight: 600;
    }

    QPushButton:hover {
        background: #2858c9;
    }

    QPushButton#secondary {
        background: #e9eef7;
        color: #26334d;
    }

    QPushButton#secondary:hover {
        background: #dce4f2;
    }

    QPushButton#danger {
        background: #d64545;
    }

    QPushButton#danger:hover {
        background: #b93636;
    }

    QListWidget {
        background: #fbfcfe;
        border: 1px solid #e0e6ef;
        border-radius: 8px;
        padding: 5px;
    }

    QListWidget::item {
        padding: 10px;
        border-bottom: 1px solid #edf0f5;
    }

    QListWidget::item:selected {
        background: #e8efff;
        color: #18366e;
    }

    QLabel#status {
        color: #657189;
        padding: 4px 0;
    }
)");

type_combo_->addItem("Carro");
type_combo_->addItem("Motocicleta");

year_spin_->setRange(1886, 2100);
year_spin_->setValue(2026);

specific_value_spin_->setRange(1, 10000);
specific_value_spin_->setValue(4);

auto* root = new QHBoxLayout(this);
root->setContentsMargins(16, 16, 16, 16);
root->setSpacing(16);

auto* sidebar = new QFrame(this);
sidebar->setObjectName("sidebar");
sidebar->setFixedWidth(215);

auto* side_layout = new QVBoxLayout(sidebar);
side_layout->setContentsMargins(18, 22, 18, 18);
side_layout->setSpacing(10);

auto* brand = new QLabel("PROTECTION", sidebar);
brand->setObjectName("brand");

auto* brand_sub = new QLabel("VEHICLE SYSTEM", sidebar);
brand_sub->setObjectName("brandSub");

side_layout->addWidget(brand);
side_layout->addWidget(brand_sub);
side_layout->addSpacing(28);

auto* nav_title = new QLabel("SISTEMA", sidebar);
nav_title->setStyleSheet(
    "color:#8190ab;font-size:11px;font-weight:700;"
);

side_layout->addWidget(nav_title);

auto* dashboard = make_button("Dashboard", "secondary");
dashboard->setEnabled(false);
side_layout->addWidget(dashboard);

auto* vehicle_nav = make_button("Veículos", "secondary");
vehicle_nav->setEnabled(false);
side_layout->addWidget(vehicle_nav);

side_layout->addStretch();

auto* version = new QLabel("TP3 • C++20 • Qt6", sidebar);
version->setStyleSheet("color:#8190ab;font-size:11px;");
side_layout->addWidget(version);

root->addWidget(sidebar);

auto* content = new QWidget(this);

auto* content_layout = new QVBoxLayout(content);
content_layout->setContentsMargins(4, 2, 4, 2);
content_layout->setSpacing(14);

auto* header = new QVBoxLayout;

auto* title = new QLabel("Dashboard de veículos", content);
title->setObjectName("pageTitle");

auto* subtitle = new QLabel(
    "Gerencie veículos usando a camada de aplicação do sistema.",
    content
);

subtitle->setObjectName("pageSub");

header->addWidget(title);
header->addWidget(subtitle);

content_layout->addLayout(header);

auto* stats = new QGridLayout;
stats->setSpacing(12);

stats->addWidget(
    make_card("VEÍCULOS CADASTRADOS", count_label_),
    0,
    0
);

stats->addWidget(
    make_card("VALOR TOTAL DE PROTEÇÃO", total_label_),
    0,
    1
);

content_layout->addLayout(stats);

auto* form_panel = new QFrame(content);
form_panel->setObjectName("panel");

auto* form_layout = new QVBoxLayout(form_panel);
form_layout->setContentsMargins(16, 14, 16, 16);

auto* form_title = new QLabel("Novo veículo", form_panel);
form_title->setStyleSheet("font-size:16px;font-weight:700;");

form_layout->addWidget(form_title);

auto* form = new QFormLayout;
form->setHorizontalSpacing(18);
form->setVerticalSpacing(10);

form->addRow("Tipo:", type_combo_);
form->addRow("Placa:", plate_edit_);
form->addRow("Modelo:", model_edit_);
form->addRow("Ano:", year_spin_);
form->addRow(specific_label_, specific_value_spin_);

form_layout->addLayout(form);

auto* form_buttons = new QHBoxLayout;
form_buttons->addStretch();

auto* add_button = make_button(
    "Adicionar veículo",
    "primary"
);

form_buttons->addWidget(add_button);

form_layout->addLayout(form_buttons);

content_layout->addWidget(form_panel);

auto* list_panel = new QFrame(content);
list_panel->setObjectName("panel");

auto* list_layout = new QVBoxLayout(list_panel);
list_layout->setContentsMargins(16, 14, 16, 14);

auto* list_header = new QHBoxLayout;

auto* list_title = new QLabel(
    "Veículos cadastrados",
    list_panel
);

list_title->setStyleSheet(
    "font-size:16px;font-weight:700;"
);

list_header->addWidget(list_title);
list_header->addStretch();

auto* remove_button = make_button(
    "Remover selecionado",
    "danger"
);

list_header->addWidget(remove_button);

list_layout->addLayout(list_header);
list_layout->addWidget(vehicle_list_, 1);

auto* actions = new QHBoxLayout;

auto* save_button = make_button(
    "Salvar JSON",
    "secondary"
);

auto* load_button = make_button(
    "Carregar JSON",
    "secondary"
);

auto* calculate_button = make_button(
    "Atualizar total"
);

actions->addWidget(save_button);
actions->addWidget(load_button);
actions->addWidget(calculate_button);
actions->addStretch();

list_layout->addLayout(actions);

content_layout->addWidget(list_panel, 1);

status_label_->setObjectName("status");
status_label_->setText("Pronto.");

content_layout->addWidget(status_label_);

root->addWidget(content, 1);

connect(
    type_combo_,
    &QComboBox::currentTextChanged,
    this,
    [this](const QString&) {
        update_specific_label();
    }
);

connect(
    add_button,
    &QPushButton::clicked,
    this,
    &vehicle_window::add_vehicle
);

connect(
    remove_button,
    &QPushButton::clicked,
    this,
    &vehicle_window::remove_vehicle
);

connect(
    save_button,
    &QPushButton::clicked,
    this,
    &vehicle_window::save_vehicles
);

connect(
    load_button,
    &QPushButton::clicked,
    this,
    &vehicle_window::load_vehicles
);

connect(
    calculate_button,
    &QPushButton::clicked,
    this,
    &vehicle_window::calculate_total
);

update_specific_label();
refresh_list();


}

vehicle_window::~vehicle_window() = default;

void vehicle_window::refresh_list()
{
vehicle_list_->clear();


for (const auto& description :
     application_->current_vehicle_descriptions()) {

    vehicle_list_->addItem(
        QString::fromStdString(description)
    );
}

count_label_->setText(
    QString::number(application_->vehicle_count())
);

total_label_->setText(
    QString("R$ %1")
        .arg(
            application_->current_total_protection_value(),
            0,
            'f',
            2
        )
);


}

void vehicle_window::add_vehicle()
{
try {
const auto plate =
plate_edit_->text().trimmed().toStdString();


    const auto model =
        model_edit_->text().trimmed().toStdString();

    const int year = year_spin_->value();

    const int specific_value =
        specific_value_spin_->value();

    if (type_combo_->currentIndex() == 0) {
        application_->add_car(
            plate,
            model,
            year,
            specific_value
        );
    } else {
        application_->add_motorcycle(
            plate,
            model,
            year,
            specific_value
        );
    }

    plate_edit_->clear();
    model_edit_->clear();

    refresh_list();

    set_status(
        "Veículo adicionado com sucesso."
    );

} catch (const domain_error& error) {

    QMessageBox::warning(
        this,
        "Dados inválidos",
        QString::fromStdString(error.what())
    );
}


}

void vehicle_window::remove_vehicle()
{
const auto* selected =
vehicle_list_->currentItem();


if (selected == nullptr) {

    QMessageBox::information(
        this,
        "Remover veículo",
        "Selecione um veículo na lista."
    );

    return;
}

const auto text =
    selected->text().toStdString();

const auto separator =
    text.find(" |");

const auto plate =
    text.substr(0, separator);

if (!application_->remove_vehicle(plate)) {

    QMessageBox::warning(
        this,
        "Remover veículo",
        "O veículo selecionado não foi encontrado."
    );

    return;
}

refresh_list();

set_status(
    "Veículo removido."
);


}

void vehicle_window::save_vehicles()
{
try {


    application_->save_current();

    set_status(
        "Dados salvos em vehicles_gui.json."
    );

    QMessageBox::information(
        this,
        "Salvar",
        "Estado salvo em vehicles_gui.json."
    );

} catch (const std::exception& error) {

    QMessageBox::critical(
        this,
        "Erro ao salvar",
        QString::fromUtf8(error.what())
    );
}


}

void vehicle_window::load_vehicles()
{
try {


    application_->load_current();

    refresh_list();

    set_status(
        "Dados carregados de vehicles_gui.json."
    );

} catch (const std::exception& error) {

    QMessageBox::critical(
        this,
        "Erro ao carregar",
        QString::fromUtf8(error.what())
    );
}


}

void vehicle_window::calculate_total()
{
refresh_list();


set_status(
    "Total de proteção atualizado."
);


}

void vehicle_window::update_specific_label()
{
if (type_combo_->currentIndex() == 0) {


    specific_label_->setText("Portas:");

    specific_value_spin_->setSuffix(
        " portas"
    );

    specific_value_spin_->setValue(4);

} else {

    specific_label_->setText(
        "Cilindrada:"
    );

    specific_value_spin_->setSuffix(
        " cc"
    );

    specific_value_spin_->setValue(500);
}


}

void vehicle_window::set_status(
const QString& message
)
{
status_label_->setText(message);
}
