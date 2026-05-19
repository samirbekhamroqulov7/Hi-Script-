#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""lang_typescript.py"""
from lang_template import generate_lang_data

CHAPTERS = [
    ("Введение в TypeScript", "🚀", ["Что такое TypeScript", "Установка tsc", "tsconfig.json", "Hello World", "Компиляция", "Типы vs JavaScript", "Playground", "VS Code + TS", "Strict mode", "Первый проект", "ts-node", "Декларации .d.ts", "DefinitelyTyped", "npm @types", "Миграция из JS", "Преимущества TS", "Версии TypeScript", "ESLint + TS", "Prettier", "Итоги: настройка"]),
    ("Базовые типы", "📝", ["number", "string", "boolean", "null/undefined", "any", "unknown", "never", "void", "object", "Array<T>", "Tuple", "Enum", "Literal types", "Union types |", "Intersection types &", "Type aliases", "Type assertions as", "Non-null assertion !", "Const assertions", "Итоги: типизация"]),
    ("Функции и типизация", "⚙️", ["Типизация параметров", "Возвращаемый тип", "Optional параметры ?", "Default параметры", "Rest параметры", "Overloads", "Generic функции", "Arrow functions типы", "Callback типы", "void vs undefined", "never в функциях", "this параметр", "Function type", "Predicate types", "Assertion functions", "Conditional return", "Infer в функциях", "Currying типы", "Higher-order functions", "Итоги: типобезопасные утилиты"]),
    ("Интерфейсы и типы", "📋", ["interface определение", "Optional properties", "Readonly", "Index signatures", "Extending interfaces", "Implements", "interface vs type", "Declaration merging", "Hybrid types", "Generic interfaces", "Callable interfaces", "Constructable", "Mapped types", "Utility types Partial", "Required/Pick/Omit", "Record", "Exclude/Extract", "ReturnType/Parameters", "Awaited", "Итоги: API типы"]),
    ("Классы", "🏗️", ["class в TypeScript", "Модификаторы доступа", "readonly поля", "Parameter properties", "abstract классы", "implements interface", "Generic классы", "static члены", "Decorators", "Accessor decorators", "Method decorators", "Class decorators", "Property decorators", "Metadata reflection", "Mixins", "this type", "Override", "Satisfies", "Using/Disposable", "Итоги: DI контейнер"]),
    ("Generics", "🧬", ["Generic функции", "Generic классы", "Generic интерфейсы", "Constraints extends", "keyof", "typeof", "Mapped types", "Conditional types", "infer keyword", "Distributive conditionals", "Template literal types", "Recursive types", "Variadic tuple types", "Const type parameters", "Satisfies operator", "NoInfer", "Generic defaults", "Higher-kinded types", "Type-level programming", "Итоги: type-safe ORM"]),
    ("Продвинутые типы", "🔮", ["Discriminated unions", "Type guards", "Type narrowing", "Assertion functions", "Branded types", "Opaque types", "Phantom types", "Template literal types", "Pattern matching types", "Recursive conditional", "Variadic tuples", "Mapped type modifiers", "Key remapping", "Intrinsic string types", "Satisfies", "const assertions", "Module augmentation", "Global augmentation", "Declaration files", "Итоги: type challenges"]),
    ("Модули и пространства", "📚", ["ES Modules", "CommonJS interop", "import/export", "Re-exports", "Default exports", "Namespace", "Module resolution", "Path aliases", "Barrel files", "Dynamic imports", "Type-only imports", "Module declarations", "Ambient modules", "Global types", "Triple-slash directives", "Project references", "Composite projects", "Declaration maps", "Package.json exports", "Итоги: монорепо"]),
    ("Асинхронность", "⚡", ["Promise<T>", "async/await типы", "Async generators", "AsyncIterable", "Error handling async", "Promise.all типы", "Promise.race типы", "AbortSignal", "Retry patterns", "Concurrent patterns", "Rate limiting", "Queue patterns", "Event emitter типы", "Observable типы", "RxJS основы", "Stream types", "Worker threads типы", "Async context", "Disposable async", "Итоги: async утилиты"]),
    ("Обработка ошибок", "🛡️", ["Error типы", "Custom Error classes", "Result type pattern", "Either type", "Option/Maybe type", "Type-safe errors", "Exhaustive checks", "never для ошибок", "Error boundaries", "Validation", "Zod schema", "io-ts", "Type guards для ошибок", "Assertion functions", "Panic pattern", "Recovery patterns", "Logging типы", "Error codes enum", "Discriminated error unions", "Итоги: error handling lib"]),
    ("React + TypeScript", "⚛️", ["FC типы", "Props типизация", "Children типы", "Event handlers", "Refs типы", "useState<T>", "useReducer типы", "useContext типы", "Custom hooks типы", "Generic components", "Render props типы", "HOC типы", "Forwarded refs", "Polymorphic components", "Discriminated props", "Template literal props", "Strict event types", "Form типизация", "API hooks типы", "Итоги: UI библиотека"]),
    ("Node.js + TypeScript", "🖥️", ["Настройка Node+TS", "Express типы", "Middleware типы", "Request/Response", "Router типы", "Validation middleware", "Auth типы", "Database типы", "ORM (Prisma/TypeORM)", "API response types", "Error middleware", "Testing типы", "Jest + TS", "Supertest", "Environment types", "Config validation", "Logger типы", "Dependency injection", "Monorepo setup", "Итоги: REST API"]),
    ("Тестирование", "🧪", ["Jest + TypeScript", "Vitest", "Type testing", "Mock типы", "Spy типы", "Test utilities", "Fixture types", "E2E типы (Playwright)", "API testing types", "Snapshot testing", "Coverage", "TDD с типами", "Property-based testing", "Contract testing", "Integration tests", "Test doubles", "Assertion helpers", "Custom matchers", "CI/CD testing", "Итоги: test suite"]),
    ("Паттерны проектирования", "🎨", ["Builder pattern", "Factory pattern", "Singleton", "Observer", "Strategy", "Command", "State machine", "Visitor", "Adapter", "Decorator pattern", "Proxy pattern", "Repository", "Unit of Work", "CQRS", "Event Sourcing", "Middleware pattern", "Plugin system", "DI container", "Module pattern", "Итоги: архитектура"]),
    ("Утилиты типов", "🔧", ["Partial<T>", "Required<T>", "Readonly<T>", "Record<K,V>", "Pick<T,K>", "Omit<T,K>", "Exclude<U,E>", "Extract<U,E>", "NonNullable<T>", "ReturnType<F>", "Parameters<F>", "ConstructorParameters", "InstanceType<C>", "ThisParameterType", "OmitThisParameter", "Awaited<T>", "NoInfer<T>", "Свои utility types", "Conditional utilities", "Итоги: type toolkit"]),
    ("Задачи: Типы", "🧵", ["Реализовать Pick", "Реализовать Readonly", "Tuple to Object", "First of Array", "Length of Tuple", "Exclude реализация", "Awaited реализация", "If type", "Concat types", "Includes type", "Push/Unshift type", "Parameters реализация", "ReturnType реализация", "Omit реализация", "Deep Readonly", "Chainable Options", "Last of Array", "Pop type", "Promise.all type", "Итоги: type gymnastics"]),
    ("Задачи: Строки", "🔤", ["Trim type", "Capitalize type", "Replace type", "CamelCase type", "KebabCase type", "Snake_case type", "String to Union", "Length of String type", "Append to String", "StartsWith type", "EndsWith type", "Join type", "Split type", "StringToNumber", "Repeat type", "Drop char", "Template parser", "Printf type", "Path params type", "Итоги: string types"]),
    ("Задачи: Объекты", "🗂️", ["Deep Partial", "Deep Required", "Deep Readonly", "Flatten Object", "Merge types", "Diff types", "Intersection type impl", "Mutable type", "Required Keys", "Optional Keys", "Get type by path", "Set type by path", "Object entries type", "Object fromEntries", "Tuple to Union", "Union to Intersection", "Union to Tuple", "IsUnion", "Permutation type", "Итоги: object types"]),
    ("Задачи: Функции", "⚙️", ["Typed curry", "Typed pipe", "Typed compose", "Typed memoize", "Typed debounce", "Typed throttle", "Typed retry", "Typed EventEmitter", "Typed middleware", "Typed validator", "Typed builder", "Typed state machine", "Typed router", "Typed DI", "Typed ORM query", "Typed form", "Typed API client", "Typed test helpers", "Typed logger", "Итоги: typed utils"]),
    ("Задачи: Алгоритмы", "🧠", ["Type-safe Stack", "Type-safe Queue", "Type-safe LinkedList", "Type-safe Tree", "Type-safe Graph", "Fibonacci type-level", "Add type-level", "Subtract type-level", "Multiply type-level", "Compare type-level", "Sort type-level", "Binary type-level", "Roman numerals type", "FizzBuzz type", "Tic-tac-toe type", "Chess validator type", "JSON parser type", "SQL parser type", "Regex type", "Итоги: type computing"]),
    ("Финальный проект", "🏆", ["Планирование", "Архитектура", "Monorepo (Turborepo)", "Shared types package", "API layer", "Validation (Zod)", "Auth system", "Database (Prisma)", "Testing strategy", "CI/CD", "Docker", "Deployment", "Monitoring", "Documentation (TSDoc)", "Performance", "Security", "Accessibility", "Code review", "Open source", "Итоги: full-stack TS"]),
]

YOUTUBE_POOL = [
    ("BwuLxPH8IDs", "TypeScript Full Course - freeCodeCamp"),
    ("30LWjhZzg50", "TypeScript Tutorial - Net Ninja"),
    ("BCg4U1FzN20", "TypeScript Crash Course"),
    ("gieEQFIfgYc", "TypeScript Generics"),
    ("zQnBQ4tB3ZA", "TypeScript Advanced Types"),
    ("WBPrJSw7yQA", "TypeScript + React"),
    ("d56mG7DezGs", "TypeScript Design Patterns"),
    ("H91aqUHn8sE", "TypeScript Node.js"),
]

CODE_TEMPLATES = {
    0: [("const msg: string = 'Hello TS!';\nconsole.log(msg);", "Hello TS!")],
    1: [("let x: number = 42;\nconsole.log(typeof x);", "number"), ("const arr: number[] = [1,2,3];\nconsole.log(arr.length);", "3")],
    2: [("function add(a: number, b: number): number { return a+b; }\nconsole.log(add(3,4));", "7")],
    3: [("interface User { name: string; age?: number; }\nconst u: User = {name: 'A'};\nconsole.log(u.name);", "A")],
    4: [("class Box<T> { constructor(public value: T) {} }\nconsole.log(new Box(42).value);", "42")],
    5: [("type Id<T> = T;\nconst x: Id<number> = 5;\nconsole.log(x);", "5")],
    6: [("type IsString<T> = T extends string ? 'yes' : 'no';\nconst r: IsString<'hi'> = 'yes';\nconsole.log(r);", "yes")],
    7: [("export const VERSION = '1.0';\nconsole.log(VERSION);", "1.0")],
    8: [("async function fetchData(): Promise<number> { return 42; }\nfetchData().then(console.log);", "42")],
    9: [("class AppError extends Error { code: number; constructor(m: string, c: number) { super(m); this.code = c; } }", "Custom error class")],
    10: [("// React: const App: FC<{name: string}> = ({name}) => <h1>{name}</h1>", "Component renders")],
    11: [("// Express: app.get('/api', (req: Request, res: Response) => res.json({ok: true}));", "{ok: true}")],
    12: [("// test('adds', () => { expect(add(1,2)).toBe(3); });", "Test passes")],
    13: [("// Builder pattern with types\nconst config = new ConfigBuilder().setPort(3000).build();", "Config created")],
    14: [("type MyPick<T, K extends keyof T> = { [P in K]: T[P] };", "Utility type")],
    15: [("type Reverse<S extends string> = S extends `${infer F}${infer R}` ? `${Reverse<R>}${F}` : '';", "Type-level reverse")],
    16: [("type TrimLeft<S extends string> = S extends ` ${infer R}` ? TrimLeft<R> : S;", "Type-level trim")],
    17: [("type DeepPartial<T> = { [K in keyof T]?: T[K] extends object ? DeepPartial<T[K]> : T[K] };", "Deep partial type")],
    18: [("type Curry<F> = F extends (a: infer A, ...r: infer R) => infer Ret ? (a: A) => Curry<(...r: R) => Ret> : F;", "Typed curry")],
    19: [("type Fib<N extends number> = /* type-level fibonacci */;", "Type computing")],
    20: [("console.log('TypeScript Project OK');", "TypeScript Project OK")],
}

ERROR_TEMPLATES = {
    0: [("let x: string = 5;", "Type 'number' is not assignable to type 'string'")],
    1: [("const x: number = '5';", "Type 'string' is not assignable to type 'number'")],
    2: [("function f(x: string) { return x * 2; }", "Оператор * не применим к типу string")],
    3: [("interface A { x: number; }\nconst a: A = {};", "Property 'x' is missing")],
    4: [("class A { private x = 5; }\nnew A().x;", "Property 'x' is private")],
    5: [("type X = string & number;", "Тип never — string и number не пересекаются")],
}


def get_data():
    return generate_lang_data("typescript", "TypeScript", CHAPTERS, YOUTUBE_POOL, CODE_TEMPLATES, ERROR_TEMPLATES)
