#include "style.h"

style::style() {
    ui->supprimerLivre->setStyleSheet(
        "QPushButton {"
        "    background-color: #d93829;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 4px;"
        "    padding: 6px 12px;"
        "    font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "    background-color: #b82b1e;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #962015;"
        "}"
        );
}
