#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDebug>

#include <sol/sol.hpp>

#include "hellolua.h"

void luatest()
{
    sol::state lua;
    lua.open_libraries(sol::lib::base, sol::lib::string, sol::lib::os, sol::lib::math);

    lua.new_usertype<HelloLua>("HelloLua",
                               // Constructor
                               sol::constructors<HelloLua()>(),
                               // Methods
                               "greet", &HelloLua::sayHello,
                               "printNumber", &HelloLua::sayHelloNumber,                               
                               "getNumber", &HelloLua::getNumbers,
                               "helloWorld", &HelloLua::sayHelloWorld
                               );

    lua.safe_script(R"(
        hl:helloWorld()
        a=hl:getNumber(4)
        hl:printNumber(a)
    )", [](lua_State*, sol::protected_function_result pfr) {
                        sol::error err = pfr;

                        qDebug() << "LUA Script failure:" << err.what();

                        return pfr;
                    });
}

void registerObject(QQmlApplicationEngine &engine, HelloLua &hl, const QString &name)
{
    qDebug() << engine.rootObjects();

    for (auto i : engine.rootObjects()) {
        auto t=i->findChild<QObject*>(name);
        if (t) {
            hl.registerQObject(t);
        } else {
            qDebug() << "Object not found" << name;
        }
    }
}

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);    

    QQmlApplicationEngine engine;

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.loadFromModule("luatestsol2", "Main");

    HelloLua hl(&app);

    QQmlContext* rootContext = engine.rootContext();
    rootContext->setContextProperty("lua", &hl);

    registerObject(engine, hl, "testing");
    registerObject(engine, hl, "dummy");

    // ??  double free or corruption (!prev)
    registerObject(engine, hl, "rect");
    registerObject(engine, hl, "pallo");

    return app.exec();
}
