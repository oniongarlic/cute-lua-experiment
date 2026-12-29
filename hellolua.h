#ifndef HELLOLUA_H
#define HELLOLUA_H

#include <QObject>
#include <QVariant>
#include <QTimer>
#include <QVector2D>
#include <QVector3D>
#include <QVector4D>

#define SOL_ALL_SAFETIES_ON 1

#include <sol/sol.hpp>

class HelloLua : public QObject
{
    Q_OBJECT
public:
    explicit HelloLua(QObject *parent = nullptr);
    ~HelloLua();

    Q_INVOKABLE bool setScript(const QString &src);

    Q_INVOKABLE void sayHello(QString name);

    Q_INVOKABLE void sayHelloWorld();

    Q_INVOKABLE void sayHelloNumber(int n);

    Q_INVOKABLE void sayHelloNumbers(int n, float f);

    Q_INVOKABLE int getNumbers(int n);

    Q_INVOKABLE void printVariant(const QVariant src);

    Q_INVOKABLE void startTimer();
    Q_INVOKABLE void stopTimer();
    Q_INVOKABLE void setTimerInterval(int msec);

    Q_INVOKABLE bool runScript(const QString &src);
    Q_INVOKABLE void callFunction(const QString &func);

    Q_INVOKABLE bool invokeCoroutine(const QString &func);

    void registerQObject(QObject *obj, bool propterties=true, bool methods=true);

signals:
    void scriptError();

protected:
    void registerQObjectProperties(QObject *obj, const QMetaObject *metaObject, std::string &name, sol::table &luaObject);
    void registerQObjectMethods(QObject *obj, const QMetaObject *metaObject, std::string &name, sol::table &luaObject);
    void prepareArguments(sol::variadic_args &args, const QMetaMethod &method);

    QString debugTable(sol::table &table);
    void registerQObjectPropertySetter(QObject *obj, sol::table &luaObject, QMetaProperty &prop);
private:
    sol::state lua;
    QString error;

    sol::function ticker_func;
    QTimer m_timer;

    QMetaMethodArgument ma[10];
    QString str[10];
    QVariant vars[10];
    int ints[10];
    double floats[10];
    bool bools[10];

    QVector3D tmp_vec3;

    void script_timer_cb();

    //sol::coroutine coroutine;

    QList<sol::coroutine *> m_coroutines;

    QList<sol::table *> m_atable;

    QList<sol::table> m_registered;

    void lua_trigger(sol::coroutine *c, int milliseconds);
};

#endif // HELLOLUA_H
