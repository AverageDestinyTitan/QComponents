#include <QObject>
#include <QQuickItem>
#include <qquickwindow.h>
#include <QMouseEvent>

class Q_TitleBar : public QQuickItem{
    Q_OBJECT
    QML_NAMED_ELEMENT(TB)
    Q_PROPERTY(bool maximizeOverFS READ maximizeOnDblClick WRITE setMaximizeOnDblClick  NOTIFY maximizeOnDblClickChanged  FINAL)

public:
    Q_TitleBar(QQuickItem* parent = nullptr){
        qDebug()<<"TB constructor called!";
        this ->setAcceptedMouseButtons(Qt::LeftButton);
        QObject::connect(this, &QQuickItem::xChanged, this, [&](){this ->setX(0);});
        QObject::connect(this, &QQuickItem::yChanged, this, [&](){this ->setY(0);});
    }

    enum TB_MinimizeStyle{
        Windows,
        Kolibri
    };
    Q_ENUM(TB_MinimizeStyle)
    Q_SIGNAL void maximizeOnDblClickChanged();

    void setMaximizeOnDblClick(bool val){
        if(val != m_neverFullscreen){
            m_neverFullscreen = val;
            emit maximizeOnDblClickChanged();
        }
    }
    bool maximizeOnDblClick(){ return m_neverFullscreen; }



protected:
    void mousePressEvent(QMouseEvent* event)override{event ->accept(); window()->startSystemMove();}

    void mouseDoubleClickEvent(QMouseEvent* event)override{
        qDebug()<<"double clicked!";
        QQuickWindow* wnd = this ->window();

        if(event ->modifiers() == static_cast<Qt::KeyboardModifier>(0x06000000)){ // Ctrl && Shift keys pressed
            if(m_minimizeStyle == Windows){wnd ->setVisibility(QWindow::Minimized);}

            else{
                if(wnd->height() > this ->height()){
                    m_prevHeight = wnd->height();
                    wnd ->setHeight(this ->height());
                }else{
                    wnd->setHeight(m_prevHeight);
                }

            }
        } // ![Modifier path END]
        else{
            if(wnd->visibility() == QWindow::Windowed){
                if(m_neverFullscreen == true) wnd ->setVisibility(QWindow::Maximized);
                if(m_neverFullscreen == false) wnd ->setVisibility(QWindow::FullScreen);
            }else{
                wnd ->setHeight(m_prevHeight);
                wnd->setVisibility(QWindow::Windowed);
                // wnd->setFlag(Qt::WindowType::WindowStaysOnTopHint, false);
            }
        }
    } // ![mouseDoubleClickEvent]


private:
    TB_MinimizeStyle m_minimizeStyle = Kolibri;
    bool m_neverFullscreen = true;
    qreal m_prevHeight = 0;
    // QPoint m_prevPos = QPoint(0, 0);
};